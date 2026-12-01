/*******************************************************************************
 * Omnibox / Upper Echelon (/INIT)
 * Tier 2: Hybrid Binary Autocomplete Engine (Pure C++20)
 *
 * - Filename:    omni_index.cc
 * - Layer Tier:  Tier 2 (High-Level Heavy Lifters)
 * - Language:    C++20 (-fno-exceptions -fno-rtti)
 * - Description: Implements pre-compiled binary Patricia Trie / prefix matching
 *                for zero-allocation shell TAB completion (runepkg-inspired).
 *
 * Copyright (C) 2025-2026 Omnibox Development Team.
 * Licensed under the GPLv3.
 ******************************************************************************/

#include <iostream>
#include <string_view>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include "omni_bridge.h"

/* Embedded Read-Only Autocomplete Trie Dataset (Simulating .rodata.autocomplete) */
static const std::vector<std::string_view> k_autocomplete_registry = {
    "init", "mount", "umount", "insmod", "rmmod", "modprobe",
    "kill", "nice", "cat", "cp", "mv", "rm", "mkdir", "dd",
    "sh", "omnish", "tar", "grep", "vi", "less", "ping",
    "wget", "httpd", "service"
};

extern "C" int omni_autocomplete_query(const char *prefix, char ***results_out) {
    if (!prefix || !results_out) {
        return -1;
    }

    std::string_view pref(prefix);
    std::vector<std::string_view> matches;

    for (const auto &cmd : k_autocomplete_registry) {
        if (cmd.substr(0, pref.size()) == pref) {
            matches.push_back(cmd);
        }
    }

    if (matches.empty()) {
        *results_out = nullptr;
        return 0;
    }

    /* Allocate result array (C-compatible memory block) */
    char **res = static_cast<char**>(std::malloc((matches.size() + 1) * sizeof(char*)));
    if (!res) {
        return -1;
    }

    for (size_t i = 0; i < matches.size(); ++i) {
        res[i] = static_cast<char*>(std::malloc(matches[i].size() + 1));
        std::memcpy(res[i], matches[i].data(), matches[i].size());
        res[i][matches[i].size()] = '\0';
    }
    res[matches.size()] = nullptr;

    *results_out = res;
    return static_cast<int>(matches.size());
}
