# Professional warning set. Treat every warning as a bug to fix, not noise.
function(course_warnings target)
    target_compile_options(${target} PRIVATE
        -Wall -Wextra -Wpedantic
        -Wshadow                 # a local variable hides another one
        -Wconversion             # implicit narrowing, e.g. double -> int
        -Wsign-conversion        # signed <-> unsigned mixups
        -Wnon-virtual-dtor       # polymorphic class without virtual destructor
        -Wold-style-cast         # (int)x instead of static_cast<int>(x)
        -Woverloaded-virtual
        -Wnull-dereference
    )
endfunction()
