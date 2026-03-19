cmake_minimum_required(VERSION 3.16)
project(NewsApp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Qt 路径配置
set(CMAKE_PREFIX_PATH "D:/application/QT/6.10.2/mingw_64")

# 查找 Qt 组件
find_package(Qt6 COMPONENTS
    Core
    Gui
    Widgets
    Sql
    REQUIRED
)

# 源文件
set(MODEL_SOURCES
    models/NewsItem.cpp
    models/NewsItem.h
    models/NewsStorage.cpp
    models/NewsStorage.h
)

set(VIEWMODEL_SOURCES
    viewmodels/NewsViewModel.cpp
    viewmodels/NewsViewModel.h
)

set(VIEW_SOURCES
    views/NewsItemWidget.cpp
    views/NewsItemWidget.h
    views/NewsListView.cpp
    views/NewsListView.h
)

set(SERVICE_SOURCES
    services/NewsService.cpp
    services/NewsService.h
)

# 创建可执行文件
add_executable(${PROJECT_NAME}
    main.cpp
    ${MODEL_SOURCES}
    ${VIEWMODEL_SOURCES}
    ${VIEW_SOURCES}
    ${SERVICE_SOURCES}
)

# 链接 Qt 库
target_link_libraries(${PROJECT_NAME}
    PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Sql
)

# 包含目录
target_include_directories(${PROJECT_NAME}
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/models
    ${CMAKE_CURRENT_SOURCE_DIR}/viewmodels
    ${CMAKE_CURRENT_SOURCE_DIR}/views
    ${CMAKE_CURRENT_SOURCE_DIR}/services
)

# Windows 平台配置：复制 Qt DLL 到输出目录
if(WIN32)
    # 设置调试后缀
    set(DEBUG_SUFFIX "")
    if(CMAKE_BUILD_TYPE MATCHES "Debug")
        set(DEBUG_SUFFIX "d")
    endif()

    # 获取 Qt 的安装前缀（find_package 已经找到了）
    get_target_property(QT_BIN_DIR Qt6::Core LOCATION)
    get_filename_component(QT_BIN_DIR "${QT_BIN_DIR}" DIRECTORY)

    # 确保路径正确
    message(STATUS "Looking for Qt DLLs in: ${QT_BIN_DIR}")

    # 复制平台插件 (qwindows)
    set(PLUGIN_PATH "${QT_BIN_DIR}/../plugins/platforms/qwindows${DEBUG_SUFFIX}.dll")
    # 如果调试版插件不存在，尝试找发布版
    if(NOT EXISTS "${PLUGIN_PATH}")
        set(PLUGIN_PATH "${QT_BIN_DIR}/../plugins/platforms/qwindows.dll")
    endif()

    if(EXISTS "${PLUGIN_PATH}")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E make_directory
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>/plugins/platforms/"
                COMMENT "Creating platforms directory..."
        )
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy
                "${PLUGIN_PATH}"
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>/plugins/platforms/"
                COMMENT "Copying Qt platform plugin..."
        )
    endif()

    # 复制 SQLite 驱动插件
    set(SQLITE_PLUGIN_PATH "${QT_BIN_DIR}/../plugins/sqldrivers/qsqlite${DEBUG_SUFFIX}.dll")
    if(NOT EXISTS "${SQLITE_PLUGIN_PATH}")
        set(SQLITE_PLUGIN_PATH "${QT_BIN_DIR}/../plugins/sqldrivers/qsqlite.dll")
    endif()

    if(EXISTS "${SQLITE_PLUGIN_PATH}")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E make_directory
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>/plugins/sqldrivers/"
                COMMENT "Creating sqldrivers directory..."
        )
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy
                "${SQLITE_PLUGIN_PATH}"
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>/plugins/sqldrivers/"
                COMMENT "Copying SQLite driver plugin..."
        )
    else()
        message(WARNING "SQLite driver plugin not found at: ${SQLITE_PLUGIN_PATH}")
    endif()

    # 复制 Qt 核心 DLL (Core, Gui, Widgets, Sql)
    foreach(QT_LIB Core Gui Widgets Sql)
        set(DLL_PATH "${QT_BIN_DIR}/Qt6${QT_LIB}${DEBUG_SUFFIX}.dll")

        # 关键修复：如果带 'd' 的调试版不存在，就使用不带 'd' 的版本
        if(NOT EXISTS "${DLL_PATH}" AND CMAKE_BUILD_TYPE MATCHES "Debug")
            set(DLL_PATH "${QT_BIN_DIR}/Qt6${QT_LIB}.dll")
            message(WARNING "Debug DLL Qt6${QT_LIB}d.dll not found. Falling back to release Qt6${QT_LIB}.dll")
        endif()

        if(EXISTS "${DLL_PATH}")
            add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy
                    "${DLL_PATH}"
                    "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
                    COMMENT "Copying Qt6${QT_LIB}.dll..."
            )
        else()
            message(WARNING "Qt6 ${QT_LIB} DLL not found at: ${DLL_PATH}")
        endif()
    endforeach()
endif()

# 安装规则
install(TARGETS ${PROJECT_NAME}
        BUNDLE DESTINATION .
        RUNTIME DESTINATION bin
)