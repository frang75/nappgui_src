#------------------------------------------------------------------------------
# This is part of NAppGUI build system
# See README.md and LICENSE.txt
#------------------------------------------------------------------------------

macro(removeFlag list flag)
    string(REGEX REPLACE "${flag}" "" ${list} ${${list}})
endmacro()

#------------------------------------------------------------------------------

macro(addFlag list flag)
    set("${list}" "${${list}} ${flag}")
endmacro()

#------------------------------------------------------------------------------
macro(nap_msvc_flags runtimeLib)

    # Disable C++ Exceptions
    removeFlag(CMAKE_CXX_FLAGS "/EHsc")

    # C Runtime library (static/dynamic)
    set(RTFLAGS "/MDd;/MTd;/MD;/MT")
    foreach(config ${CMAKE_CONFIGURATION_TYPES})
        string(TOUPPER ${config} config)

        # Remove previous C Runtime library configs
        foreach(flag ${RTFLAGS})
            removeFlag(CMAKE_CXX_FLAGS_${config} "${flag}")
            removeFlag(CMAKE_C_FLAGS_${config} "${flag}")
        endforeach()

        if (${runtimeLib} STREQUAL "static")
            if (${config} STREQUAL "DEBUG")
                addFlag(CMAKE_CXX_FLAGS_${config} "/MTd")
                addFlag(CMAKE_C_FLAGS_${config} "/MTd")
            else()
                addFlag(CMAKE_CXX_FLAGS_${config} "/MT")
                addFlag(CMAKE_C_FLAGS_${config} "/MT")
            endif()
        elseif (${runtimeLib} STREQUAL "dynamic")
            if (${config} STREQUAL "DEBUG")
                addFlag(CMAKE_CXX_FLAGS_${config} "/MDd")
                addFlag(CMAKE_C_FLAGS_${config} "/MDd")
            else()
                addFlag(CMAKE_CXX_FLAGS_${config} "/MD")
                addFlag(CMAKE_C_FLAGS_${config} "/MD")
            endif()
        else()
            message(FATAL_ERROR "Unknown runtime library ${runtimeLib}")
        endif()

    endforeach()

    set(CMAKE_EXE_LINKER_FLAGS  "${CMAKE_EXE_LINKER_FLAGS} /MANIFEST:NO")

endmacro()

#------------------------------------------------------------------------------

macro(nap_msvc_toolset)

    # DO Nothing
    # CMake 'MSVC_VERSION' is equivalent to '_MSC_VER' macro defined by MSVC compilers

    # MSVC_VERSION (_MSC_VER)
    # 1936 = 17.6 Visual Studio 2022 (v143 toolset)
    # 1935 = 17.5 Visual Studio 2022 (v143 toolset)
    # 1934 = 17.4 Visual Studio 2022 (v143 toolset)
    # 1933 = 17.3 Visual Studio 2022 (v143 toolset)
    # 1932 = 17.2 Visual Studio 2022 (v143 toolset)
    # 1930 = 17.0 Visual Studio 2022 (v143 toolset)

    # 1929 = 16.10/11 Visual Studio 2019 (v142 toolset)
    # 1928 = 16.8/9 Visual Studio 2019 (v142 toolset)
    # 1927 = 16.7 Visual Studio 2019 (v142 toolset)
    # 1926 = 16.6 Visual Studio 2019 (v142 toolset)
    # 1925 = 16.5 Visual Studio 2019 (v142 toolset)
    # 1924 = 16.4 Visual Studio 2019 (v142 toolset)
    # 1923 = 16.3 Visual Studio 2019 (v142 toolset)
    # 1922 = 16.2 Visual Studio 2019 (v142 toolset)
    # 1921 = 16.1 Visual Studio 2019 (v142 toolset)
    # 1920 = 16.0 Visual Studio 2019 (v142 toolset)

    # 1916 = 15.9 Visual Studio 2017 (v141 toolset)
    # 1915 = 15.8 Visual Studio 2017 (v141 toolset)
    # 1914 = 15.7 Visual Studio 2017 (v141 toolset)
    # 1913 = 15.6 Visual Studio 2017 (v141 toolset)
    # 1912 = 15.5 Visual Studio 2017 (v141 toolset)
    # 1911 = 15.3 Visual Studio 2017 (v141 toolset)
    # 1910 = 15.0 Visual Studio 2017 (v141 toolset)

    # 1900 = 14.0 Visual Studio 2015 (v140 toolset)
    # 1800 = 12.0 Visual Studio 2013 (v120 toolset)
    # 1700 = 11.0 Visual Studio 2012 (v110 toolset)
    # 1600 = 10.0 Visual Studio 2010 (v100 toolset)
    # 1500 = 9.0 Visual Studio 2008 (v90 toolset)
    # 1400 = 8.0 Visual Studio 2005 (v80 toolset)
    # 1310 = 7.1 Visual Studio .NET 2003
    # 1300 = 7.0 Visual Studio .NET 2002
    # 1200 = 6.0 Visual Studio 6.0

    #
    # CMake Visual Studio 2015 Problem in Windows 10
    # https://gitlab.kitware.com/cmake/cmake/issues/16713
    # For solving (cmake-gui)
    # 1) Delete CMake Cache
    # 2) Push [Add Entry] Name=CMAKE_SYSTEM_VERSION ; Type=STRING ; Value=8.1
    # 3) [Configure] (Visual Studio 14 2015) Generator
    # 4) [Generate]
    # 5) That's all!
    #
    # For solving in command line
    # cmake -G "Visual Studio 14" -DCMAKE_SYSTEM_VERSION=8.1
    #
    if(MSVC_VERSION GREATER 1929)
        set(CMAKE_VS_PLATFORM_TOOLSET "v143")

    elseif(MSVC_VERSION GREATER  1919)
        set(CMAKE_VS_PLATFORM_TOOLSET "v142")

    elseif(MSVC_VERSION GREATER 1909)
        set(CMAKE_VS_PLATFORM_TOOLSET "v141")

    elseif(MSVC_VERSION GREATER 1899)
        set(CMAKE_VS_PLATFORM_TOOLSET "v140")

    elseif(MSVC_VERSION GREATER 1799)
        set(CMAKE_VS_PLATFORM_TOOLSET "v120")

    elseif(MSVC_VERSION GREATER 1699)
        set(CMAKE_VS_PLATFORM_TOOLSET "v110")

    elseif(MSVC_VERSION GREATER 1599)
        set(CMAKE_VS_PLATFORM_TOOLSET "v100")

    elseif(MSVC_VERSION GREATER 1499)
        set(CMAKE_VS_PLATFORM_TOOLSET "v90")

    elseif(MSVC_VERSION GREATER 1399)
        set(CMAKE_VS_PLATFORM_TOOLSET "v80")

    elseif(MSVC_VERSION EQUAL 1004)
        set(CMAKE_VS_PLATFORM_TOOLSET "v141_xp")

    elseif(MSVC_VERSION EQUAL 1003)
        set(CMAKE_VS_PLATFORM_TOOLSET "v140_xp")

    elseif(MSVC_VERSION EQUAL 1002)
        set(CMAKE_VS_PLATFORM_TOOLSET "v120_xp")

    elseif(MSVC_VERSION EQUAL 1001)
        set(CMAKE_VS_PLATFORM_TOOLSET "v110_xp")

    else()
        message(FATAL_ERROR "Unknows VS Platform Toolset from MSVC_VERSION")

    endif()

endmacro()

