// amber.cpp
// amber: Amber's Demonstration Client
// Copyright (C) 2026 Jeffrey M. Engelmann

#include <Windows.h>
#include <wil/filesystem.h>
#include <maggie/maggie.h>
#include <treasure/treasure.h>
#include <print>

int main()
{
    // Demonstrate direct dependence on wil
    wil::unique_hfile f(
        CreateFileW(
            L"fake.txt",
            GENERIC_READ,
            FILE_SHARE_READ,
            nullptr,
            OPEN_EXISTING,
            FILE_ATTRIBUTE_NORMAL,
            nullptr));

    if (!f)
    {
        // Demonstrate dependence on treasure (and, transitively, wil)
        auto const x = treasure::get_system_message<std::string>(
            GetLastError());

        std::println("Could not open fake file: {}",
            x ? *x : "Could not retrieve system message.");
    }
    else
    {
        std::println("The fake file was not fake!");
    }

    // Demonstrate dependence on maggie (and, transitively, wil)
    return SUCCEEDED(hi_maggie(7)) ? 0 : 1;
}

///////////////////////////////////////////////////////////////////////////////
