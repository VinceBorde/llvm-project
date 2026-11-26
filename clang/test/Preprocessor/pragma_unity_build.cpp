// '#pragma clang unity_build' in the primary file makes every direct (depth-1)
// #include be treated as main-file content, so file-scope warnings fire for it.

// RUN: rm -rf %t
// RUN: split-file %s %t

// Pragma present: file-scope warnings fire for the directly #included .cpp.
// RUN: %clang_cc1 -std=c++17 -fsyntax-only -Wunused-variable -Wunreachable-code-break -verify=pragma %t/main_pragma.cpp

// Pragma absent: the same warnings are suppressed for the #included .cpp.
// RUN: %clang_cc1 -std=c++17 -fsyntax-only -Wunused-variable -Wunreachable-code-break -verify=nopragma %t/main_nopragma.cpp

// Pragma outside the primary file: ignored, no effect.
// RUN: %clang_cc1 -std=c++17 -fsyntax-only -Wunused-variable -Wunknown-pragmas -verify=ignored %t/main_ignored.cpp

// Only depth-1 includes are affected: a header included by the included .cpp is not.
// RUN: %clang_cc1 -std=c++17 -fsyntax-only -Wunused-variable -verify=depth %t/main_depth.cpp

//--- unity_src.cpp
static int unusedInUnitySrc = 42;        // pragma-warning {{unused variable 'unusedInUnitySrc'}}
int unityFn(int i) {
    switch (i) {
        case 0: return 1; break;        // pragma-warning {{'break' will never be executed}}
    }
    return 0;
}

//--- main_pragma.cpp
#pragma clang unity_build
#include "unity_src.cpp"

//--- main_nopragma.cpp
// nopragma-no-diagnostics
#include "unity_src.cpp"

//--- bad_pragma_src.cpp
#pragma clang unity_build                // ignored-warning {{unknown pragma ignored}}
static int unusedInBadSrc = 7;

//--- main_ignored.cpp
#include "bad_pragma_src.cpp"

//--- depth_header.h
static int unusedInHeader = 1;

//--- depth_src.cpp
#include "depth_header.h"
static int unusedInDepthSrc = 2;        // depth-warning {{unused variable 'unusedInDepthSrc'}}

//--- main_depth.cpp
#pragma clang unity_build
#include "depth_src.cpp"
