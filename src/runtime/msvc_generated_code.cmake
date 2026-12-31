# MSVC-only host compiler policy, not a generated guest-code modification.
function(tsfp_configure_generated_msvc target generated_dir)
    find_package(Python3 COMPONENTS Interpreter REQUIRED)
    get_filename_component(project_root "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../.." ABSOLUTE)
    set(TSFP_MSVC_GENERATED_DIR "${generated_dir}")
    set(policy "${CMAKE_BINARY_DIR}/generated/msvc-generated-code.cmake")
    execute_process(COMMAND "${Python3_EXECUTABLE}" "${project_root}/tools/build/msvc_generated_code.py"
        --generated-dir "${generated_dir}" --output "${policy}"
        RESULT_VARIABLE result OUTPUT_VARIABLE report ERROR_VARIABLE error)
    if(NOT result EQUAL 0)
        message(FATAL_ERROR "MSVC generated-code compatibility policy failed: ${report}${error}")
    endif()
    message(STATUS "${report}")
    include("${policy}")
    set_target_properties(${target} PROPERTIES
        VS_GLOBAL_UseMultiToolTask true VS_GLOBAL_EnforceProcessCountAcrossBuilds true)
    # Optional profile-guided Release build; see docs/agent-context/profile-guided-build.md.
    # Continuation units stay ordinary objects: MSVC's whole-program back end
    # crashes on them, and they hold no hot code.
    if(TSFP_PROFILE_MODE)
        file(GLOB continuations "${generated_dir}/recomp_context_*.c")
        file(READ "${CMAKE_BINARY_DIR}/generated/msvc-generated-code.json" exceptions)
        string(JSON count LENGTH "${exceptions}")
        if(count GREATER 0)
            math(EXPR last "${count}-1")
            foreach(i RANGE ${last})
                string(JSON name GET "${exceptions}" ${i} source)
                list(APPEND continuations "${generated_dir}/${name}")
            endforeach()
        endif()
        list(REMOVE_DUPLICATES continuations)
        set_property(SOURCE ${continuations} APPEND PROPERTY COMPILE_OPTIONS "$<$<CONFIG:Release>:/GL->")
        # Relative name: the linker runs in the binary directory, whose path may contain spaces.
        if(TSFP_PROFILE_MODE STREQUAL "Record")
            set(profile_option "/GENPROFILE:NOEXACT,NOPATH,NOTRACKEH,PGD=profile.pgd")
        else()
            set(profile_option "/USEPROFILE:PGD=profile.pgd")
        endif()
        target_link_options(${target} PRIVATE "$<$<CONFIG:Release>:/LTCG>"
            "$<$<CONFIG:Release>:${profile_option}>" "$<$<CONFIG:Release>:/CGTHREADS:8>")
    endif()
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
        "${project_root}/config/build/msvc-generated-code.json"
        "${project_root}/tools/build/msvc_generated_code.py")
endfunction()
