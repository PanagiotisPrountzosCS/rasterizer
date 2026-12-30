cmake_minimum_required(VERSION 3.30)

project(rasterizer
	DESCRIPTION "A simple c++ rasterizer"
	LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 23)

add_subdirectory(src)