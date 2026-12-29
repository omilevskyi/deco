cmake_minimum_required(VERSION 3.15)

project(deco VERSION 3.10 DESCRIPTION "Demos Commander")
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
add_compile_options(-Wall -Werror -Wshadow)

add_executable(${PROJECT_NAME}
    cap.c
    choice.c
    cmd.c
    com.c
    dir.c
    draw.c
    edit.c
    env.c
    ex.c
    help.c
    hexview.c
    key.c
    main.c
    menu.c
    mh.c
    pw.c
    rec.c
    run.c
    scr.c
    tty.c
    ut.c
    view.c
)
target_link_libraries(${PROJECT_NAME} ncurses)

install(TARGETS ${PROJECT_NAME}
    DESTINATION bin
)
install(FILES deco.1 deco-ru.1
    DESTINATION share/man/man1
)
install(FILES menu profile
    DESTINATION lib/deco
)
install(FILES help/e.general help/e.edit help/e.view help/e.hexview
    DESTINATION lib/deco/help
)

include(CTest)
option(DECO_ENABLE_SANITIZERS "Enable ASan/UBSan for tests when supported" OFF)
option(DECO_ENABLE_COVERAGE "Enable gcov/llvm-cov style coverage flags for tests" OFF)

if(BUILD_TESTING)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(CRITERION REQUIRED IMPORTED_TARGET criterion)

    add_executable(test_deco
        tests/test_support.c
        tests/test_env.c
        tests/test_ut.c
        tests/test_rec.c
        tests/test_dir.c
        tests/test_ex_writeinit.c
        env.c
        ut.c
        rec.c
        dir.c
    )
    target_include_directories(test_deco PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    target_link_libraries(test_deco PRIVATE PkgConfig::CRITERION)
    target_compile_options(test_deco PRIVATE -Wno-strict-prototypes)

    if(DECO_ENABLE_SANITIZERS AND CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(test_deco PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_link_options(test_deco PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
    endif()

    if(DECO_ENABLE_COVERAGE AND CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(test_deco PRIVATE -O0 -g --coverage)
        target_link_options(test_deco PRIVATE --coverage)
    endif()

    add_test(NAME unit-all COMMAND test_deco --jobs=1)
    add_test(NAME unit-env COMMAND test_deco --jobs=1 --filter=env/*)
    add_test(NAME unit-ut COMMAND test_deco --jobs=1 --filter=ut/*)
    add_test(NAME unit-rec COMMAND test_deco --jobs=1 --filter=rec/*)
    add_test(NAME unit-dir COMMAND test_deco --jobs=1 --filter=dir/*)
endif()
