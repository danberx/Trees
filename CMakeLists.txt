cmake_minimum_required(VERSION 3.30)
project(tree)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


find_package(Qt6 COMPONENTS
  Core
  Gui
  Widgets
  REQUIRED)

add_executable(tree main.cpp avl.h cart.h rb-tree.h splay-tree.h tree.cpp tree.h)
target_link_libraries(tree
  Qt::Core
  Qt::Gui
  Qt::Widgets
)

