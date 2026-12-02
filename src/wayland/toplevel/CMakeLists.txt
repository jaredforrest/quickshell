qt_add_library(quickshell-wayland-toplevel-management STATIC
	wlr_toplevel.cpp
	qml.cpp
)

qt_add_qml_module(quickshell-wayland-toplevel-management
	URI Quickshell.Wayland._ToplevelManagement
	VERSION 0.1
	DEPENDENCIES QtQml
)

qs_add_module_deps_light(quickshell-wayland-toplevel-management
	Quickshell Quickshell.Wayland
)

install_qml_module(quickshell-wayland-toplevel-management)

wl_proto(wlp-foreign-toplevel wlr-foreign-toplevel-management-unstable-v1 "${CMAKE_CURRENT_SOURCE_DIR}")
wl_proto(wlp-toplevel-identity lumen-toplevel-identity-v1 "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_options(wlp-toplevel-identity PRIVATE -Werror)
target_compile_options(quickshell-wayland-toplevel-management PRIVATE -Werror)

target_link_libraries(quickshell-wayland-toplevel-management PRIVATE
	Qt::Quick Qt::WaylandClient Qt::WaylandClientPrivate wayland-client
	wlp-foreign-toplevel
	wlp-toplevel-identity
)

qs_module_pch(quickshell-wayland-toplevel-management SET large)

target_link_libraries(quickshell PRIVATE quickshell-wayland-toplevel-managementplugin)

if (LUMEN_TOPLEVEL_IDENTITY_TESTS)
	find_package(Qt6 REQUIRED COMPONENTS Test)
	find_library(IDENTITY_WAYLAND_SERVER wayland-server REQUIRED)
	set(IDENTITY_TEST_HEADERS)
	foreach (protocol lumen-toplevel-identity-v1 wlr-foreign-toplevel-management-unstable-v1)
		set(header "${CMAKE_CURRENT_BINARY_DIR}/${protocol}-server.h")
		add_custom_command(OUTPUT "${header}" COMMAND Wayland::Scanner server-header
			"${CMAKE_CURRENT_SOURCE_DIR}/${protocol}.xml" "${header}"
			DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/${protocol}.xml")
		list(APPEND IDENTITY_TEST_HEADERS "${header}")
	endforeach()
	add_executable(lumen-toplevel-identity-test identity_reply_test.cpp ${IDENTITY_TEST_HEADERS})
	target_include_directories(lumen-toplevel-identity-test PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
	target_link_libraries(lumen-toplevel-identity-test PRIVATE Qt::Core Qt::Test
		wlp-toplevel-identity wlp-foreign-toplevel wayland-client ${IDENTITY_WAYLAND_SERVER})
	target_compile_options(lumen-toplevel-identity-test PRIVATE -Werror -fsanitize=address,undefined -fno-omit-frame-pointer)
	target_link_options(lumen-toplevel-identity-test PRIVATE -fsanitize=address,undefined)
endif()
