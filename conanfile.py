from conan import ConanFile
from conan.tools.cmake import cmake_layout, CMakeToolchain


class ConanApplication(ConanFile):
    package_type = "application"
    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeDeps"

    def layout(self):
        # Flatten the build tree so generators land in
        #   build/generators/conan_toolchain.cmake
        # rather than the default
        #   build/build/Release/generators/conan_toolchain.cmake.
        self.folders.build = "build"
        self.folders.generators = "generators"

    def generate(self):
        tc = CMakeToolchain(self)
        tc.user_presets_path = False
        tc.generate()

    def requirements(self):
        for req in self.conan_data.get("requirements", []):
            self.requires(req)

    def build_requirements(self):
        for req in self.conan_data.get("test_requirements", []):
            self.test_requires(req)

    def configure(self):
        # Align the C++ standard with the project (CMakeLists.txt sets C++20)
        self.settings.compiler.cppstd = "20"

        # Start from minimal Qt: only the essential modules (Core, Gui, etc.)
        self.options["qt"].shared = True
        self.options["qt"].essential_modules = True

        # Selectively enable only what the fire effect needs
        self.options["qt"].gui = True
        self.options["qt"].qtdeclarative = True      # QML + Quick scene graph
        self.options["qt"].qtshadertools = True       # Shader compilation for QML

        # Avoid pulling in system dependencies we don't use.
        # (essential_modules already omits the big optional modules like
        # qtwebengine, qtcharts, etc., so those don't need explicit False.)
        self.options["qt"].with_dbus = False
        self.options["qt"].qtbase_sqldrivers = False
        self.options["qt"].with_pq = False
