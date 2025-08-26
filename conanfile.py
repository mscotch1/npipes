from conan import ConanFile
from conan.tools.cmake import CMake, cmake_layout


class npipes(ConanFile):
    name = "npipes"
    version = "0.1"
    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeDeps", "CMakeToolchain"
    requires = None
    options = {"shared": [True, False]}
    default_options = {
        "shared": False,
        "pdcurses/*:shared": False,
    }

    def layout(self):
        cmake_layout(self)

    def requirements(self):
        if self.settings.os == "Windows":
            self.requires("pdcurses/3.9")

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()
