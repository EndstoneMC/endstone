cmake_minimum_required(VERSION 3.15)
project(endstone_core LANGUAGES CXX)

find_package(asio REQUIRED)
find_package(base64 REQUIRED)
find_package(Boost REQUIRED)
find_package(concurrentqueue REQUIRED)
find_package(cpptrace REQUIRED)
find_package(date REQUIRED)
find_package(EnTT REQUIRED)
find_package(libdeflate REQUIRED)
find_package(magic_enum REQUIRED)
find_package(nlohmann_json REQUIRED)
set(PYBIND11_FINDPYTHON ON)
find_package(pybind11 CONFIG REQUIRED)
find_package(replxx REQUIRED)
find_package(Snappy REQUIRED)
find_package(sentry REQUIRED)
find_package(spdlog REQUIRED)
find_package(tomlplusplus REQUIRED)
find_package(zstr CONFIG REQUIRED)

add_library(endstone_core
        crash_handler.cpp
        game_mode.cpp
        logger_factory.cpp
        message.cpp
        metrics.cpp
        nbt.cpp
        os.cpp
        player.cpp
        registry.cpp
        server.cpp
        type.cpp
        signal_handler.cpp
        skin.cpp
        actor/actor.cpp
        actor/actor_type.cpp
        actor/item.cpp
        ban/ip_ban_list.cpp
        ban/player_ban_list.cpp
        block/block.cpp
        block/block_data.cpp
        block/block_face.cpp
        block/block_state.cpp
        block/block_to_place.cpp
        block/block_type.cpp
        boss/boss_bar.cpp
        console/console.cpp
        command/block_command_sender.cpp
        command/command_lexer.cpp
        command/command_map.cpp
        command/command_origin_wrapper.cpp
        command/command_sender.cpp
        command/command_usage_parser.cpp
        command/console_command_sender.cpp
        command/minecraft_command_adapter.cpp
        command/minecraft_command_wrapper.cpp
        command/defaults/ban_command.cpp
        command/defaults/ban_ip_command.cpp
        command/defaults/ban_list_command.cpp
        command/defaults/pardon_command.cpp
        command/defaults/pardon_ip_command.cpp
        command/defaults/plugins_command.cpp
        command/defaults/reload_command.cpp
        command/defaults/restart_command.cpp
        command/defaults/seed_command.cpp
        command/defaults/status_command.cpp
        command/defaults/version_command.cpp
        damage/damage_source.cpp
        enchantments/enchantment.cpp
        entity/activation_range.cpp
        form/form_codec.cpp
        inventory/meta/book_meta.cpp
        inventory/meta/crossbow_meta.cpp
        inventory/meta/item_meta.cpp
        inventory/meta/map_meta.cpp
        inventory/meta/writable_book_meta.cpp
        inventory/inventory.cpp
        inventory/item_factory.cpp
        inventory/item_metas.cpp
        inventory/item_stack.cpp
        inventory/item_type.cpp
        inventory/player_inventory.cpp
        inventory/recipe.cpp
        lang/language.cpp
        level/chunk.cpp
        level/chunk_build_order_policy.cpp
        level/chunk_task_queue.cpp
        level/dimension.cpp
        level/level.cpp
        level/player_chunk_loader_data.cpp
        level/prioritised_task_queue.cpp
        map/map_canvas.cpp
        map/map_renderer.cpp
        map/map_view.cpp
        network/batched_network_peer.cpp
        network/compressed_network_peer.cpp
        network/data_packet.cpp
        network/http_server.cpp
        network/http_signaling_server.cpp
        network/intervalled_counter.cpp
        network/nethernet_address_cache.cpp
        network/stun_client.cpp
        permissions/default_permissions.cpp
        permissions/permissible_base.cpp
        plugin/cpp_plugin_loader.cpp
        plugin/plugin_manager.cpp
        plugin/python_plugin_loader.cpp
        plugin/service_manager.cpp
        proxy/endgate.cpp
        scheduler/async_task.cpp
        scheduler/scheduler.cpp
        scheduler/task.cpp
        scheduler/thread_pool_executor.cpp
        scoreboard/criteria.cpp
        scoreboard/objective.cpp
        scoreboard/score.cpp
        scoreboard/scoreboard.cpp
        scoreboard/scoreboard_packet_sender.cpp
        spdlog/console_log_sink.cpp
        spdlog/file_log_sink.cpp
        spdlog/level_formatter.cpp
        spdlog/spdlog_adapter.cpp
        spdlog/text_formatter.cpp
        spdlog/thread_formatter.cpp
        util/allocating_rate_limiter.cpp
        util/socket_address.cpp
        util/staggered_rate_limiter.cpp
        util/uuid.cpp
        waypoints/server_waypoint_manager.cpp
        waypoints/waypoint_transmitter.cpp
)
add_library(endstone::core ALIAS endstone_core)
set_target_properties(endstone_core PROPERTIES CXX_STANDARD 23 CXX_STANDARD_REQUIRED ON)
target_include_directories(endstone_core PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../../)
target_link_libraries(endstone_core PUBLIC
        bedrock::bedrock
        endstone::endstone
        aklomp::base64
        boost::boost
        concurrentqueue::concurrentqueue
        cpptrace::cpptrace
        date::date
        EnTT::EnTT
        libdeflate::libdeflate_static
        magic_enum::magic_enum
        nlohmann_json::nlohmann_json
        pybind11::pybind11
        replxx::replxx
        Snappy::snappy
        sentry::sentry
        spdlog::spdlog
        tomlplusplus::tomlplusplus
        zstr::zstr)
target_link_libraries(endstone_core PUBLIC asio::asio)
target_link_libraries(endstone_core PUBLIC ${CMAKE_DL_LIBS})
target_compile_definitions(endstone_core PUBLIC PYBIND11_DETAILED_ERROR_MESSAGES)
if (MSVC)
    target_compile_options(endstone_core PRIVATE /O2 /DNDEBUG /Gy)
endif ()
if (WIN32)
    target_compile_definitions(endstone_core PRIVATE _WIN32_WINNT=0x0A00)
    target_link_libraries(endstone_core PRIVATE version)
endif ()
if (UNIX)
    target_compile_options(endstone_core PRIVATE -O2 -DNDEBUG)
endif ()

include(GNUInstallDirs)
install(TARGETS endstone_core
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
