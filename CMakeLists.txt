cmake_minimum_required(VERSION 3.16)
project(db3 VERSION 1.3 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_compile_options(
    -Wall
    -Wextra
    -Wno-unused-parameter   # UNIX-conditional code leaves params unused outside that guard
    -Werror
)

# Single static library containing all three layers
add_library(db3 STATIC
    free/fr_close.c
    free/fr_fill.c
    free/fr_find.c
    free/fr_free.c
    free/fr_open.c
    free/fr_read.c
    free/fr_write.c
    free/fr_zero.c
    btree/bt_creat.c
    btree/bt_delet.c
    btree/bt_eqkey.c
    btree/bt_gtkey.c
    btree/bt_insrt.c
    btree/bt_keycm.c
    btree/bt_ltkey.c
    btree/bt_remov.c
    btree/bt_trav.c
    btree/bt_undfl.c
    mkf/kcheck.c
    mkf/kclose.c
    mkf/kdelete.c
    mkf/kf_acces.c
    mkf/kf_datal.c
    mkf/kf_datau.c
    mkf/kf_indxl.c
    mkf/kf_keysz.c
    mkf/kf_trav.c
    mkf/kinsert.c
    mkf/knext.c
    mkf/knextkey.c
    mkf/kopen.c
    mkf/kprev.c
    mkf/kread.c
    mkf/kseekkey.c
    mkf/ktrydele.c
    mkf/ktrynext.c
    mkf/ktryprev.c
    mkf/ktryread.c
    mkf/kunlock.c
    mkf/kwrite.c
    mkf/mkf.c
    text/tx_free.c
    text/tx_read.c
    text/tx_write.c
)
target_include_directories(db3 PUBLIC ${CMAKE_SOURCE_DIR})

# Install rules
include(GNUInstallDirs)
install(TARGETS db3
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(FILES db3.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/db3)

# pkg-config
configure_file(db3.pc.in db3.pc @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/db3.pc
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)

# Test programs
enable_testing()

add_executable(bttest testing/bttest.c)
target_link_libraries(bttest PRIVATE db3)
add_test(NAME bttest COMMAND bttest)

add_executable(bttest1 testing/bttest1.c)
target_link_libraries(bttest1 PRIVATE db3)
add_test(NAME bttest1 COMMAND bttest1)

add_executable(test_suite testing/test_suite.c)
target_link_libraries(test_suite PRIVATE db3)
add_test(NAME test_suite COMMAND test_suite)
