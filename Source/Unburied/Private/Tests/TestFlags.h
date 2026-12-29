#pragma once

#include "Misc/AutomationTest.h"

/** Where and when every test of this project runs. */
inline constexpr EAutomationTestFlags TestFlags = EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter;
