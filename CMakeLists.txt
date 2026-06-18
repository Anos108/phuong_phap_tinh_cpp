cmake_minimum_required(VERSION 3.14)
project(phuong_phap_tinh_cpp CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -O2)
endif()

set(SOURCES
    chuong1/sai_so.cpp
    chuong1/so_phay_dong_ieee.cpp
    chuong2/chia_doi.cpp
    chuong2/lap.cpp
    chuong2/tiep_tuyen.cpp
    chuong2/day_cung.cpp
    chuong3/gauss.cpp
    chuong3/gauss_jordan.cpp
    chuong3/phan_tich_lu.cpp
    chuong3/lap_jacobi.cpp
    chuong3/lap_gauss_seidel.cpp
    chuong4/lap_krylov_power.cpp
    chuong4/khong_gian_con.cpp
    chuong5/noi_suy_lagrange.cpp
    chuong5/noi_suy_newton.cpp
    chuong5/noi_suy_spline.cpp
    chuong5/binh_phuong_toi_thieu.cpp
    chuong6/dao_ham.cpp
    chuong6/tich_phan_hinh_thang.cpp
    chuong6/tich_phan_simpson.cpp
    chuong6/tich_phan_gauss.cpp
    chuong6/tich_phan_monte_carlo.cpp
    chuong7/euler.cpp
    chuong7/euler_giua_heun.cpp
    chuong7/runge_kutta4.cpp
    chuong7/sai_phan_pde.cpp
)

foreach(src ${SOURCES})
    get_filename_component(name ${src} NAME_WE)
    get_filename_component(dir ${src} DIRECTORY)
    add_executable(${dir}_${name} ${src})
    if(NOT MSVC)
        target_link_libraries(${dir}_${name} m)
    endif()
endforeach()
