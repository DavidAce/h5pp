cmake_minimum_required(VERSION 3.26)
project(external-fmt)
if(INIT_CACHE_FILE)
    set(INIT_CACHE_ARG -C${INIT_CACHE_FILE})
endif()
include(GNUInstallDirs)
include(ExternalProject)
include("${CMAKE_CURRENT_LIST_DIR}/../SourceArchive.cmake")
h5pp_source_archive(FMT
        "https://github.com/fmtlib/fmt/archive/12.2.1.tar.gz"
        "SHA256=449374d74f31b67796dece454d59b93e6f1538efcce0e9ac78000c98142c139e")

ExternalProject_Add(external_fmt
#        URL         https://github.com/fmtlib/fmt/archive/9.1.0.tar.gz
#        URL         https://github.com/fmtlib/fmt/archive/10.1.0.tar.gz
#        URL         https://github.com/fmtlib/fmt/archive/11.0.2.tar.gz
#        URL         https://github.com/fmtlib/fmt/archive/11.1.2.tar.gz
#        URL         https://github.com/fmtlib/fmt/archive/11.2.0.tar.gz
        ${H5PP_SOURCE_ARGS}
#        URL_MD5     2914e3ac33595103d6b27c87364b034f #6.1.2
#        URL_MD5     370757a0bae552679b6481d24d768ece #7.0.0
#        URL_MD5     7d5af964c6633ef90cd6a47be3afe6a0 #8.0.1
#        URL_MD5     fe7f1585844b14c647bd332ad5562832 #8.1.1
#        URL_MD5     21fac48cae8f3b4a5783ae06b443973a #9.1.0
#        URL_MD5     a2704b768020b5e02bcb72cb65be60cc #10.1.0
#        URL_MD5     3fe10c5184c8ecd0d2f9536c1b1ae95c #11.0.2
#        URL_MD5     186f3378c5c9eb4c1d704dbc2359a759 #11.1.2
#        URL_MD5     2f3701cada629ca455c3388d1089f5bd #11.2.0
#        URL_MD5     26b069b5ef0c33eff04c5dc42a209544 #12.0.0
        PREFIX      ${CMAKE_BINARY_DIR}
        INSTALL_DIR ${CMAKE_INSTALL_PREFIX}
        USES_TERMINAL_DOWNLOAD TRUE
        USES_TERMINAL_CONFIGURE TRUE
        USES_TERMINAL_BUILD TRUE
        USES_TERMINAL_INSTALL TRUE
        CMAKE_ARGS
         ${INIT_CACHE_ARG}
        -DCMAKE_INSTALL_PREFIX:PATH=<INSTALL_DIR>
        -DCMAKE_INSTALL_RPATH:PATH=<INSTALL_DIR>/${CMAKE_INSTALL_LIBDIR}
        -DCMAKE_SKIP_BUILD_RPATH:BOOL=OFF
        -DCMAKE_BUILD_WITH_INSTALL_RPATH:BOOL=OFF
        -DCMAKE_INSTALL_RPATH_USE_LINK_PATH:BOOL=ON
        -DCMAKE_INSTALL_MESSAGE=LAZY
        # fmt flags
        -DFMT_TEST:BOOL=OFF
        -DFMT_DOC:BOOL=OFF
        )
