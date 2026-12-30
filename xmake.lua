set_project("EnableOreUI")
set_version("1.0.1")
set_allowedplats("windows", "android")
add_rules("mode.release", "mode.debug")

if is_plat("android") then
    add_repositories("liteldev-repo https://github.com/LiteLDev/xmake-repo.git")
    add_requires("preloader_android 0.2.3")
end

target("EnableOreUI")
    set_kind("shared")
    if is_plat("windows") then
        set_languages("c++17")
        add_files("src/EnableOreUI-Windows.cpp")
        add_syslinks("kernel32")
    elseif is_plat("android") then
        add_files("src/EnableOreUI-Android.S")
        add_packages("preloader_android")
        set_strip("all")
    end
