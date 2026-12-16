#------------------------------------------------------------------------------
# This is part of NAppGUI build system
# See README.md and LICENSE.txt
#------------------------------------------------------------------------------

include(CheckCCompilerFlag)
include(CheckCXXCompilerFlag)

#------------------------------------------------------------------------------

function(nap_warn_check lang resultVar)
    set(tests "")
    foreach(flag ${ARGN})
        string(REGEX REPLACE "^-Wno-" "-W" test "${flag}")
        list(APPEND tests "${test}")
    endforeach()

    list(LENGTH tests numFlags)
    if (numFlags EQUAL 1)
        string(MAKE_C_IDENTIFIER "NAP_HAS_${lang}${tests}" checkVar)
    else()
        string(MD5 hash "${lang};${tests}")
        string(SUBSTRING ${hash} 0 16 hash)
        set(checkVar "NAP_HAS_${lang}_ALL_${hash}")
    endif()

    set(CMAKE_REQUIRED_QUIET TRUE)
    if (lang STREQUAL "CXX")
        check_cxx_compiler_flag("${tests}" ${checkVar})
    else()
        check_c_compiler_flag("${tests}" ${checkVar})
    endif()

    if (${checkVar})
        set(${resultVar} ${ARGN} PARENT_SCOPE)

    elseif (numFlags EQUAL 1)
        set(${resultVar} "" PARENT_SCOPE)

    else()
        math(EXPR half "${numFlags} / 2")
        set(first "")
        set(second "")
        set(index 0)
        foreach(flag ${ARGN})
            if (index LESS half)
                list(APPEND first "${flag}")
            else()
                list(APPEND second "${flag}")
            endif()
            math(EXPR index "${index} + 1")
        endforeach()
        nap_warn_check(${lang} firstOk ${first})
        nap_warn_check(${lang} secondOk ${second})
        set(${resultVar} ${firstOk} ${secondOk} PARENT_SCOPE)

    endif()
endfunction()

#------------------------------------------------------------------------------

macro(nap_warn_flags listVar lang)
    list(APPEND ${listVar}_PENDING ${ARGN})
    set(${listVar}_LANG ${lang})
endmacro()

#------------------------------------------------------------------------------

macro(nap_warn_resolve listVar)
    if (${listVar}_PENDING)
        nap_warn_check(${${listVar}_LANG} _napWarnOk ${${listVar}_PENDING})
        list(APPEND ${listVar} ${_napWarnOk})
        set(${listVar}_PENDING "")
    endif()
endmacro()

#------------------------------------------------------------------------------
# Visual Studio Additional Warnings: Extracted from here:
# https://msdn.microsoft.com/en-us/library/23k5d385(v=vs.140).aspx
#
# 'Manual' activation of compiler warning disabled by default in -W4
#  We don't use -Wall for compile problems in VS2017
# https://developercommunity.visualstudio.com/content/problem/174539/objbaseh-error-when-compiling-with-permissive-and.html
#------------------------------------------------------------------------------

macro(nap_warn_msvc listVar)
    set(${listVar}
        # Warning level
        "/W4"
        "/wd4530"   # Disable C++ exception handler used, but unwind semantics are not enabled. Specify /EHsc
        "/wd4514"   # Disable 'function' : unreferenced inline function has been removed
        "/wd4625"   # Disable 'derived class' : copy constructor was implicitly defined as deleted because a base class copy constructor is inaccessible or deleted
        "/wd4626"   # Disable 'derived class' : assignment operator was implicitly defined as deleted because a base class assignment operator is inaccessible or deleted
        "/wd4098"   # Disable linker mixed (static/dynamic) runtime library warnings
        "/wd4099"   # Disable linker "pdb" warnings
        "/wd4577"   # 'noexcept' used with no exception handling mode specified; termination on exception is not guaranteed. Specify /EHsc

        # Additional warning over W4
        # (level 4) enumerator 'identifier' in a switch of enum 'enumeration' is not explicitly handled by a case label.
        "/w44061"

        # (level 4) enumerator 'identifier' in a switch of enum 'enumeration' is not handled
        "/w44062"

        # (level 3) 'operator/operation': unsafe conversion from 'type of expression' to 'type required'
        "/w44191"

        # (level 4) 'identifier': conversion from 'type1' to 'type2', possible loss of data
        "/w44242"

        # (level 4) 'operator': conversion from 'type1' to 'type2', possible loss of data
        "/w44254"

        # (level 4) 'function': no function prototype given: converting '()' to '(void)'
        "/w44255"

        # (level 4) 'function': member function does not override any base class virtual member function
        "/w44263"

        # (level 1) 'virtual_function': no override available for virtual member function from base 'class'; function is hidden
        "/w44264"

        # (level 3) 'class': class has virtual functions, but destructor is not virtual
        "/w44265"

        # (level 4) 'function': no override available for virtual member function from base 'type'; function is hidden
        "/w44266"

        # (level 3) 'operator': unsigned/negative constant mismatch
        "/w44287"

        # (level 4) nonstandard extension used : 'var' : loop control variable declared in the for-loop is used outside the for-loop scope
        "/w44289"

        # (level 4) 'operator': expression is always false
        "/w44296"

        # (level 2) 'conversion': truncation from 'type1' to 'type2'
        "/w44302"

        # (level 1) 'variable' : pointer truncation from 'type' to 'type'
        "/w44311"

        # (level 1) 'operation' : conversion from 'type1' to 'type2' of greater size
        "/w44312"

        # (level 1) behavior change: 'function' called, but a member operator was called in previous versions
        "/w44342"

        # 'this' : used in base member initializer list
        "/w44355"

        # (level 4) 'action': conversion from 'type_1' to 'type_2', signed/unsigned mismatch
        "/w44365"

        # (level 3) layout of class has changed from a previous version of the compiler due to better packing
        "/w44370"

        # (level 3) layout of class may have changed from a previous version of the compiler due to better packing of member 'member'
        "/w44371"

        # (level 4) signed/unsigned mismatch
        "/w44388"

        # (level 4) missing type specifier - int assumed. Note: C no longer supports default-int
        "/w44431"

        # (level 4) 'class1' : Object layout under /vd2 will change due to virtual base 'class2'
        "/w44435"

        # (level 4) dynamic_cast from virtual base 'class1' to 'class2' could fail in some contexts
        "/w44437"

        # (level 3) top level '__unaligned' is not implemented in this context
        "/w44444"

        # (level 4) a forward declaration of an unscoped enumeration must have an underlying type (int assumed)
        "/w44471"

        # (level 4) 'type name': type-name exceeds meta-data limit of 'limit' characters
        "/w44536"

        # (level 1) expression before comma evaluates to a function which is missing an argument list
        "/w44545"

        # (level 1) function call before comma missing argument list
        "/w44546"

        # (level 1) 'operator': operator before comma has no effect; expected operator with side-effect
        "/w44547"

        # (level 1) expression before comma has no effect; expected expression with side-effect
        "/w44548"

        # (level 1) 'operator': operator before comma has no effect; did you intend 'operator'?
        "/w44549"

        # (level 1) expression has no effect; expected expression with side-effect
        "/w44555"

        # (level 3) '__assume' contains effect 'effect'
        "/w44557"

        # (level 4) informational: catch(...) semantics changed since Visual C++ 7.1; structured exceptions (SEH) are no longer caught
        "/w44571"

        # (level 4) 'identifier' is defined to be '0': did you mean to use '#if identifier'?
        "/w44574"

        # (level 3) 'symbol1' has already been initialized by another union member in the initializer list, 'symbol2'
        "/w44608"

        # (level 3) #pragma warning: there is no warning number 'number'
        "/w44619"

        # (level 4) 'derived class': default constructor could not be generated because a base class default constructor is inaccessible
        "/w44623"

        # (level 1) digraphs not supported with -Ze. Character sequence 'digraph' not interpreted as alternate token for 'char'
        "/w44628"

        # (level 3) 'instance': construction of local static object is not thread-safe
        "/w44640"

        # (level 4) 'symbol' is not defined as a preprocessor macro, replacing with '0' for 'directives'
        "/w44668"

        # (level 4) 'symbol' : no directional parameter attribute specified, defaulting to [in]
        "/w44682"

        # (level 3) 'user-defined type': possible change in behavior, change in UDT return calling convention
        "/w44686"

        # (level 3) storing 32-bit float result in memory, possible loss of performance
        "/w44738"

        # (level 4) section name 'symbol' is longer than 8 characters and will be truncated by the linker
        "/w44767"

        # (level 3) 'symbol' : object name was truncated to 'number' characters in the debug information
        "/w44786"

        # (level 2) conversion from 'type1' to 'type2' is sign-extended. This may cause unexpected runtime behavior
        "/w44826"

        # (level 4) trigraph detected: '??%c' replaced by '%c'
        "/w44837"

        # (level 1) wide string literal cast to 'LPSTR'
        "/w44905"

        # (level 1) string literal cast to 'LPWSTR'
        "/w44906"

        # (level 1) 'declarator': a GUID can only be associated with a class, interface, or namespace
        "/w44917"

        # (level 1) illegal copy-initialization; more than one user-defined conversion has been implicitly applied
        "/w44928"

        # (level 4) we are assuming the type library was built for number-bit pointers
        "/w44931"

        # (level 1) reinterpret_cast used between related classes: 'class1' and 'class2'
        "/w44946"

        # 'function': profile-guided optimizations disabled because optimizations caused profile data to become inconsistent
        "/w44962"

        # (level 4) 'symbol': exception specification does not match previous declaration
        "/w44986"

        # (level 4) nonstandard extension used: 'throw (...)'
        "/w44987"

        # (level 4) 'symbol': variable declared outside class/function scope
        "/w44988"
    )

    if (NOT MSVC_VERSION LESS 1929)
        list(APPEND ${listVar} "/external:env:INCLUDE" "/external:W0")
    endif()

endmacro()

#------------------------------------------------------------------------------

macro(nap_warn_gcc listVar listCVar listCXXVar)

    nap_warn_flags(${listVar} C
        # Strict ISO C/C++ conformance
        -pedantic
        # Common set of warnings (uninitialized, format, parentheses, return type, switch...)
        -Wall
        # Static function defined but never used
        -Wunused-function
        # Local or static variable declared but never used
        -Wunused-variable
        # Expression result not used
        -Wunused-value)

    if (NOT ${CMAKE_SYSTEM_NAME} STREQUAL "Darwin")
        # Variable used without being initialized
        nap_warn_flags(${listVar} C -Wuninitialized)
    endif()

    nap_warn_flags(${listVar} C
        # Switch statement without default case
        -Wswitch-default
        # Switch on enum that doesn't handle all values (even with default case)
        -Wswitch-enum
        # Function parameter never used
        -Wunused-parameter
        # Extra warnings not included in -Wall (sign compare, type limits, fallthrough...)
        -Wextra)

    if (NOT CMAKE_CXX_COMPILER_VERSION VERSION_LESS 11.0.0)
        # Implicit conversion that may change a value (older GCC gives false positives)
        nap_warn_flags(${listVar} C -Wconversion)
    endif()

    nap_warn_flags(${listVar} C
        # String literals are 'const char[]': assigning them to 'char *'
        -Wwrite-strings
        # Text after #else or #endif
        -Wendif-labels
        # Arithmetic on 'void *' or function pointers
        -Wpointer-arith
        # Function declared inline that can't be inlined
        -Winline
        # Optimization pass disabled because the code is too big or complex
        -Wdisabled-optimization)

    if (${CMAKE_SYSTEM_NAME} STREQUAL "Darwin")
        # Implicit 64 to 32 bits conversion
        nap_warn_flags(${listVar} C -Wshorten-64-to-32)
    endif()

    nap_warn_flags(${listVar} C
        # strftime formats that yield a 2-digit year
        -Wformat-y2k
        # printf/scanf calls with possible security problems (non-literal format without arguments)
        -Wformat-security
        # Variable initialized with itself (int i = i;)
        -Winit-self
        # Precompiled header found but can't be used
        -Winvalid-pch
        # Packed attribute without effect on the structure layout
        -Wpacked)

    if (${CMAKE_SYSTEM_NAME} STREQUAL "Darwin")
        # Four character constants ('APPL')
        nap_warn_flags(${listVar} C -Wfour-char-constants)
    endif()

    if (NOT CMAKE_CXX_COMPILER_VERSION VERSION_LESS 4.8.0)
        # Local variable that shadows another variable, parameter or global (older GCC also warns about global functions)
        nap_warn_flags(${listVar} C -Wshadow)
    endif()

    nap_warn_flags(${listVar} C
        # Undefined identifier evaluated in #if
        -Wundef
        # Variable length arrays (not supported by MSVC)
        -Wvla)

    if (NOT CMAKE_GENERATOR STREQUAL "Xcode")
        # User-supplied include directory that does not exist
        nap_warn_flags(${listVar} C -Wmissing-include-dirs)
    endif()

    nap_warn_flags(${listVar} C
        # Disabled: string literals longer than the minimum ISO length (enabled by -pedantic)
        -Wno-overlength-strings
        # Disabled: 'long long' type (enabled by -pedantic). int64_t is required
        -Wno-long-long)

    if (${CMAKE_SYSTEM_NAME} STREQUAL "Darwin")
        # Disabled: uninitialized variables in macOS
        nap_warn_flags(${listVar} C -Wno-uninitialized)
    endif()

    nap_warn_flags(${listVar} C
        # Extended printf/scanf format checks (nonliteral, security, y2k)
        -Wformat=2
        # Disabled: format string is not a literal (functions that receive the format as parameter)
        -Wno-format-nonliteral
        # sprintf calls that may overflow the destination buffer
        -Wformat-overflow=2
        # snprintf calls that may truncate the output
        -Wformat-truncation=2
        # Duplicated conditions in if-else-if chains
        -Wduplicated-cond
        # if-else with identical branches
        -Wduplicated-branches
        # Suspicious logical operators (a == 1 && a == 2)
        -Wlogical-op
        # Implicit float to double promotion
        -Wdouble-promotion)

    nap_warn_flags(${listCVar} C
        # Function used without previous declaration
        -Wimplicit-function-declaration
        # Global function defined without previous prototype
        -Wmissing-prototypes
        # Function declared or defined without argument types: f() instead of f(void)
        -Wstrict-prototypes
        # Global function defined without previous declaration
        -Wmissing-declarations
        # Global variable defined without previous declaration (should be static)
        -Wmissing-variable-declarations
        # Declaration after statement in a block (C89)
        -Wdeclaration-after-statement
        # K&R style function definition
        -Wold-style-definition
        # 'extern' declaration inside a function
        -Wnested-externs
        # goto or switch that jumps over a variable initialization
        -Wjump-misses-init)

    nap_warn_flags(${listCXXVar} CXX
        # Class with virtual functions and non-virtual destructor
        -Wnon-virtual-dtor
        # Virtual function hidden by an overload in a derived class
        -Woverloaded-virtual)

endmacro()

#------------------------------------------------------------------------------

macro(nap_warn_clang listVar listCVar)

    nap_warn_flags(${listVar} C
        # Common set of warnings (uninitialized, format, parentheses, return type, switch...)
        -Wall
        # Extra warnings not included in -Wall (sign compare, unused parameter, cast function type...)
        -Wextra
        # Strict ISO C/C++ conformance
        -pedantic
        # All unused warnings (function, variable, value, label...)
        -Wunused
        # Static function defined but never used
        -Wunused-function
        # Local or static variable declared but never used
        -Wunused-variable
        # Expression result not used
        -Wunused-value
        # Variable used without being initialized
        -Wuninitialized
        # Disabled: 'long long' type (enabled by -pedantic). int64_t is required
        -Wno-long-long
        # Disabled: string literals longer than the minimum ISO length (enabled by -pedantic)
        -Wno-overlength-strings
        # Disabled: file not ending with a newline
        -Wno-newline-eof)

    if (${CMAKE_CXX_COMPILER_VERSION} VERSION_GREATER "3.99.9999")
        # Disabled: template variable used without a visible definition
        nap_warn_flags(${listVar} C -Wno-undefined-var-template)
    else()
        # Disabled: offsetof with non-standard member designator
        nap_warn_flags(${listVar} C -Wno-extended-offsetof)
    endif()

    nap_warn_flags(${listVar} C
        # Variable that may be used uninitialized depending on a condition
        -Wconditional-uninitialized
        # Extended printf/scanf format checks (nonliteral, security, y2k)
        -Wformat=2
        # Disabled: format string is not a literal (functions that receive the format as parameter)
        -Wno-format-nonliteral
        # Switch on enum that doesn't handle all values (even with default case)
        -Wswitch-enum
        # Unannotated fall-through between switch cases
        -Wimplicit-fallthrough
        # Cast between incompatible function types (Clang 19)
        -Wcast-function-type-mismatch
        # Implicit conversion that may change a value (sign, 64 to 32 bits, integer and float precision)
        -Wconversion
        # Implicit float to double promotion
        -Wdouble-promotion
        # Local variable that shadows another variable, parameter or global
        -Wshadow
        # Undefined identifier evaluated in #if
        -Wundef
        # Global variable defined without previous declaration (should be static)
        -Wmissing-variable-declarations
        # Variable length arrays (not supported by MSVC)
        -Wvla
        # Arithmetic on 'void *' or function pointers
        -Wpointer-arith)

    if (NOT CMAKE_CXX_COMPILER_VERSION VERSION_LESS 3.5.0)
        nap_warn_flags(${listVar} C
            # Code that will never be executed (older Clang warns about 'default: break;' in complete switches)
            -Wunreachable-code
            # Value assigned to an enum that is not one of its enumerators (older Clang also warns about explicit casts)
            -Wassign-enum)
    endif()

    if (NOT CMAKE_CXX_COMPILER_VERSION VERSION_LESS 10.0.0)
        # Suspicious use of the comma operator (older Clang also warns about for-loop increments)
        nap_warn_flags(${listVar} C -Wcomma)
    endif()

    nap_warn_flags(${listCVar} C
        # Function used without previous declaration
        -Wimplicit-function-declaration
        # Global function defined without previous prototype
        -Wmissing-prototypes
        # Function declared or defined without argument types: f() instead of f(void)
        -Wstrict-prototypes
        # Declaration after statement in a block (C89)
        -Wdeclaration-after-statement)

endmacro()

#------------------------------------------------------------------------------

macro(nap_warn_apple_clang listVar listCVar)

    nap_warn_flags(${listVar} C
        # Common set of warnings (uninitialized, format, parentheses, return type, switch...)
        -Wall
        # Extra warnings not included in -Wall (sign compare, unused parameter, cast function type...)
        -Wextra
        # Strict ISO C/C++ conformance
        -pedantic
        # Disabled: 'long long' type (enabled by -pedantic). int64_t is required
        -Wno-long-long
        # Disabled: string literals longer than the minimum ISO length (enabled by -pedantic)
        -Wno-overlength-strings
        # Disabled: file not ending with a newline
        -Wno-newline-eof)

    if (${CMAKE_CXX_COMPILER_VERSION} VERSION_LESS "10.0.0")
        # Disabled: offsetof with non-standard member designator
        nap_warn_flags(${listVar} C -Wno-extended-offsetof)
    endif()

    if (${CMAKE_CXX_COMPILER_VERSION} VERSION_GREATER "7.99.9999")
        # Disabled: template variable used without a visible definition
        nap_warn_flags(${listVar} C -Wno-undefined-var-template)
    endif()

    nap_warn_flags(${listVar} C
        # Variable that may be used uninitialized depending on a condition
        -Wconditional-uninitialized
        # Extended printf/scanf format checks (nonliteral, security, y2k)
        -Wformat=2
        # Disabled: format string is not a literal (functions that receive the format as parameter)
        -Wno-format-nonliteral
        # Switch on enum that doesn't handle all values (even with default case)
        -Wswitch-enum
        # Unannotated fall-through between switch cases
        -Wimplicit-fallthrough
        # Cast between incompatible function types (AppleClang 17)
        -Wcast-function-type-mismatch
        # Implicit conversion that may change a value (sign, 64 to 32 bits, integer and float precision)
        -Wconversion
        # Implicit float to double promotion
        -Wdouble-promotion
        # Use of an API newer than the deployment target without availability check
        -Wunguarded-availability
        # Objective-C selector without a declared method
        -Wundeclared-selector
        # Local variable that shadows another variable, parameter or global
        -Wshadow
        # Undefined identifier evaluated in #if
        -Wundef
        # Global variable defined without previous declaration (should be static)
        -Wmissing-variable-declarations
        # Variable length arrays (not supported by MSVC)
        -Wvla
        # Arithmetic on 'void *' or function pointers
        -Wpointer-arith)

    if (NOT CMAKE_CXX_COMPILER_VERSION VERSION_LESS 6.0.0)
        nap_warn_flags(${listVar} C
            # Code that will never be executed (older AppleClang warns about 'default: break;' in complete switches)
            -Wunreachable-code
            # Value assigned to an enum that is not one of its enumerators (older AppleClang also warns about explicit casts)
            -Wassign-enum)
    endif()

    if (NOT CMAKE_CXX_COMPILER_VERSION VERSION_LESS 12.0.0)
        # Suspicious use of the comma operator (older AppleClang also warns about for-loop increments)
        nap_warn_flags(${listVar} C -Wcomma)
    endif()

    nap_warn_flags(${listCVar} C
        # Global function defined without previous prototype
        -Wmissing-prototypes
        # Function declared or defined without argument types: f() instead of f(void)
        -Wstrict-prototypes
        # Declaration after statement in a block (C89)
        -Wdeclaration-after-statement)

endmacro()

#------------------------------------------------------------------------------

macro(nap_warnings)

    set(NAP_WARN_FLAGS "")
    set(NAP_WARN_CFLAGS "")
    set(NAP_WARN_CXXFLAGS "")
    set(NAP_WARN_FLAGS_PENDING "")
    set(NAP_WARN_CFLAGS_PENDING "")
    set(NAP_WARN_CXXFLAGS_PENDING "")

    if (MSVC)
        nap_warn_msvc(NAP_WARN_FLAGS)
        string(REGEX REPLACE "/W[1-3]" "" CMAKE_C_FLAGS "${CMAKE_C_FLAGS}")
        string(REGEX REPLACE "/W[1-3]" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")

    elseif (${CMAKE_CXX_COMPILER_ID} STREQUAL "GNU")
        nap_warn_gcc(NAP_WARN_FLAGS NAP_WARN_CFLAGS NAP_WARN_CXXFLAGS)

    elseif (${CMAKE_SYSTEM_NAME} STREQUAL "Darwin")
        nap_warn_apple_clang(NAP_WARN_FLAGS NAP_WARN_CFLAGS)

    else()
        nap_warn_clang(NAP_WARN_FLAGS NAP_WARN_CFLAGS)

    endif()

    nap_warn_resolve(NAP_WARN_FLAGS)
    nap_warn_resolve(NAP_WARN_CFLAGS)
    nap_warn_resolve(NAP_WARN_CXXFLAGS)

    string(REPLACE ";" " " NAP_WARN_FLAGS "${NAP_WARN_FLAGS}")
    string(REPLACE ";" " " NAP_WARN_CFLAGS "${NAP_WARN_CFLAGS}")
    string(REPLACE ";" " " NAP_WARN_CXXFLAGS "${NAP_WARN_CXXFLAGS}")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${NAP_WARN_FLAGS} ${NAP_WARN_CFLAGS}")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${NAP_WARN_FLAGS} ${NAP_WARN_CXXFLAGS}")

endmacro()
