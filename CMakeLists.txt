cmake_minimum_required(VERSION 3.20)
project(cudaStart CXX)

set(CMAKE_CXX_STANDARD 20)
add_executable(cudaStart main.cpp
        utils/Hittable.h
        utils/Sphere.h
        utils/HittableList.h
        utils/RtWeekend.h
        utils/Interval.h
        utils/Camera.h
        utils/Material.h
        utils/Metal.h
)
