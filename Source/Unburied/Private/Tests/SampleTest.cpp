#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

#if WITH_DEV_AUTOMATION_TESTS

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FUnburiedSampleTest, "Unburied.Foundations.Sample",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

// Passes, unless the command line has -FailSampleTest. Tools/CheckSetup.ps1 uses that
// switch to prove that a failing test makes Tools/Test.bat return an error code.
bool FUnburiedSampleTest::RunTest(const FString& Parameters)
{
	TestFalse(TEXT("-FailSampleTest is on the command line"),
		FParse::Param(FCommandLine::Get(), TEXT("FailSampleTest")));
	return true;
}

#endif
