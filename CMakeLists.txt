cmake_minimum_required(VERSION 3.21)
project(SIGCI VERSION 1.0.0 DESCRIPTION "Sistema de Gestion y Control de Inventarios" LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
find_package(Qt6 REQUIRED COMPONENTS Quick QuickControls2 Sql Concurrent)
qt_standard_project_setup(REQUIRES 6.8)
add_library(sigci_core STATIC
    include/models/Producto.hpp include/models/Categoria.hpp include/models/Proveedor.hpp
    src/models/Producto.cpp src/models/Categoria.cpp src/models/Proveedor.cpp
    include/patterns/MovimientoFactory.hpp
    include/models/MovimientoInventario.hpp src/models/MovimientoInventario.cpp)
set_target_properties(sigci_core PROPERTIES AUTOMOC OFF AUTOUIC OFF)
target_include_directories(sigci_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_library(sigci_inventario STATIC
    include/database/DatabaseManager.hpp src/database/DatabaseManager.cpp
    include/repositories/InventarioRepository.hpp src/repositories/InventarioRepository.cpp
    include/patterns/CSVAdapter.hpp src/patterns/CSVAdapter.cpp
    include/services/InventarioService.hpp src/services/InventarioService.cpp
    include/models/ProductoTableModel.hpp src/models/ProductoTableModel.cpp
    include/controllers/InventarioController.hpp src/controllers/InventarioController.cpp)
target_link_libraries(sigci_inventario PUBLIC sigci_core Qt6::Core Qt6::Sql Qt6::Concurrent)
qt_add_executable(SIGCI src/main.cpp)
set_source_files_properties(gui/Main.qml PROPERTIES QT_RESOURCE_ALIAS Main.qml)
qt_add_qml_module(SIGCI URI SIGCI VERSION 1.0 QML_FILES gui/Main.qml)
target_link_libraries(SIGCI PRIVATE sigci_inventario Qt6::Quick Qt6::QuickControls2 Qt6::Sql)
include(CTest)
if(BUILD_TESTING)
    add_executable(test_modelos tests/test_modelos.cpp)
    set_target_properties(test_modelos PROPERTIES AUTOMOC OFF AUTOUIC OFF)
    target_link_libraries(test_modelos PRIVATE sigci_core)
    add_test(NAME ModelosDominio COMMAND test_modelos)
    add_executable(test_inventario tests/test_inventario.cpp)
    target_link_libraries(test_inventario PRIVATE sigci_inventario)
    add_test(NAME InventarioIntegracion COMMAND test_inventario)
    add_executable(test_movimientos tests/test_movimientos.cpp)
    set_target_properties(test_movimientos PROPERTIES AUTOMOC OFF AUTOUIC OFF)
    target_link_libraries(test_movimientos PRIVATE sigci_core)
    add_test(NAME MovimientosDominio COMMAND test_movimientos)
    add_executable(test_patrones tests/test_patrones.cpp)
    target_link_libraries(test_patrones PRIVATE sigci_inventario)
    add_test(NAME PatronesDiseno COMMAND test_patrones)
    add_executable(benchmark_reportes tests/benchmark_reportes.cpp)
    target_link_libraries(benchmark_reportes PRIVATE sigci_inventario)
    add_executable(experimento_inventario tests/experimento_inventario.cpp)
    target_link_libraries(experimento_inventario PRIVATE sigci_inventario)
endif()
