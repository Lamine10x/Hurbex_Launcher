# Avertissements au maximum, traités comme des erreurs (règle d'AGENTS.md).
function(hurbex_set_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /WX /permissive- /utf-8 /Zc:__cplusplus /EHsc)
        if(HURBEX_ASAN)
            target_compile_options(${target} PRIVATE /fsanitize=address)
            # The vcpkg libraries are built without ASan: the container annotations of the
            # standard library must be off everywhere, or ASan reports false errors. Newer MSVC
            # versions also annotate std::optional (link error "mismatch detected for
            # 'annotate_optional'"): _DISABLE_STL_ANNOTATION turns them all off, present and future.
            target_compile_definitions(${target} PRIVATE _DISABLE_STL_ANNOTATION _DISABLE_VECTOR_ANNOTATION
                                                         _DISABLE_STRING_ANNOTATION)
        endif()
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
        if(HURBEX_ASAN)
            target_compile_options(${target} PRIVATE -fsanitize=address,undefined)
            target_link_options(${target} PRIVATE -fsanitize=address,undefined)
        endif()
    endif()
    if(WIN32)
        # Windows en Unicode, sans les macros min/max qui cassent std::min.
        target_compile_definitions(${target} PRIVATE UNICODE _UNICODE NOMINMAX WIN32_LEAN_AND_MEAN)
    endif()
endfunction()
