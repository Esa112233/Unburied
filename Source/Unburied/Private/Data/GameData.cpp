#include "Data/GameData.h"

#include "Dom/JsonObject.h"
#include "JsonObjectConverter.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

namespace
{
	void CheckObject(const FJsonObject& Object, const UStruct& Type, const FString& Path, TArray<FString>& Problems);

	bool IsColour(const FString& Text)
	{
		return Text.Len() == 7 && Text[0] == TEXT('#') && Text.RightChop(1).FindLastCharByPredicate([](TCHAR Char) { return !FChar::IsHexDigit(Char); }) == INDEX_NONE;
	}

	/** Checks that a value fits the property. The engine's own conversion turns bad values into 0. */
	void CheckValue(const TSharedPtr<FJsonValue>& Value, const FProperty& Property, const FString& Path, TArray<FString>& Problems)
	{
		const EJson Type = Value.IsValid() ? Value->Type : EJson::Null;

		if (const FNumericProperty* Number = CastField<FNumericProperty>(&Property))
		{
			if (Type != EJson::Number)
			{
				Problems.Add(Path + TEXT(" must be a number"));
			}
			else if (Value->AsNumber() < 0.0)
			{
				Problems.Add(Path + TEXT(" must not be negative"));
			}
			else if (Number->IsInteger() && Value->AsNumber() != FMath::FloorToDouble(Value->AsNumber()))
			{
				Problems.Add(Path + TEXT(" must be a whole number"));
			}
		}
		else if (const FStructProperty* Struct = CastField<FStructProperty>(&Property))
		{
			if (Struct->Struct == TBaseStructure<FColor>::Get())
			{
				if (Type != EJson::String || !IsColour(Value->AsString()))
				{
					Problems.Add(Path + TEXT(" must be a colour such as \"#1565FF\""));
				}
				return;
			}
			if (Type != EJson::Object)
			{
				Problems.Add(Path + TEXT(" must be a group of fields in { }"));
				return;
			}
			CheckObject(*Value->AsObject(), *Struct->Struct, Path + TEXT("."), Problems);
		}
		else if (const FArrayProperty* Array = CastField<FArrayProperty>(&Property))
		{
			if (Type != EJson::Array || Value->AsArray().IsEmpty())
			{
				Problems.Add(Path + TEXT(" must be a list in [ ] with at least one entry"));
				return;
			}
			for (int32 Index = 0; Index < Value->AsArray().Num(); ++Index)
			{
				CheckValue(Value->AsArray()[Index], *Array->Inner, FString::Printf(TEXT("%s[%d]"), *Path, Index), Problems);
			}
		}
		else if (const FMapProperty* Map = CastField<FMapProperty>(&Property))
		{
			if (Type != EJson::Object)
			{
				Problems.Add(Path + TEXT(" must be a group of entries in { }"));
				return;
			}
			for (const auto& Entry : Value->AsObject()->Values)
			{
				CheckValue(Entry.Value, *Map->ValueProp, Path + TEXT(".") + *Entry.Key, Problems);
			}
		}
		else
		{
			checkf(false, TEXT("%s has a type that game data does not support yet. Add a check for it here."), *Path);
		}
	}

	void CheckObject(const FJsonObject& Object, const UStruct& Type, const FString& Path, TArray<FString>& Problems)
	{
		for (TFieldIterator<FProperty> Property(&Type); Property; ++Property)
		{
			const FString Name = Property->GetName();
			if (Object.HasField(Name))
			{
				CheckValue(Object.TryGetField(Name), **Property, Path + Name, Problems);
			}
			else
			{
				Problems.Add(Path + Name + TEXT(" is missing"));
			}
		}
		for (const auto& Entry : Object.Values)
		{
			if (!Type.FindPropertyByName(FName(*Entry.Key)))
			{
				Problems.Add(Path + *Entry.Key + TEXT(" is not a known field. Is it misspelled?"));
			}
		}
	}

	void LoadFile(const FString& File, const UStruct& Type, void* OutStruct, TArray<FString>& Problems)
	{
		FString Text;
		if (!FFileHelper::LoadFileToString(Text, *File))
		{
			Problems.Add(TEXT("the file cannot be read"));
			return;
		}

		TSharedPtr<FJsonObject> Object;
		const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(Text);
		if (!FJsonSerializer::Deserialize(Reader, Object) || !Object.IsValid())
		{
			Problems.Add(TEXT("the file is not valid JSON. ") + Reader->GetErrorMessage());
			return;
		}

		CheckObject(*Object, Type, FString(), Problems);
		FText Reason;
		if (Problems.IsEmpty() && !FJsonObjectConverter::JsonObjectToUStruct(Object.ToSharedRef(), &Type, OutStruct, 0, 0, true, &Reason))
		{
			Problems.Add(Reason.ToString());
		}
	}
}

TArray<FString> LoadGameData(const FString& Folder, FGameData& OutData)
{
	FGameData Loaded;
	TArray<FString> AllProblems;
	for (TFieldIterator<FStructProperty> Property(FGameData::StaticStruct()); Property; ++Property)
	{
		const FString FileName = Property->GetName() + TEXT(".json");
		TArray<FString> Problems;
		LoadFile(Folder / FileName, *Property->Struct, Property->ContainerPtrToValuePtr<void>(&Loaded), Problems);
		for (const FString& Problem : Problems)
		{
			AllProblems.Add(FileName + TEXT(": ") + Problem);
		}
	}

	if (AllProblems.IsEmpty())
	{
		OutData = MoveTemp(Loaded);
	}
	return AllProblems;
}
