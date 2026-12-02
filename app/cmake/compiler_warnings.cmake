# RM MC02 v2 - compiler warning policy.
#
# Every target in this tree must compile with -Wall -Wextra -Werror.

function(rm_enable_warnings target)
    if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${target} PRIVATE -Wall -Wextra -Werror)
    endif()
endfunction()
