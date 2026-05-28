# 🌊 Wavestrap FastFlags Manager

Ultra-premium, high-performance desktop application for managing Roblox FastFlags with a modern gaming-style interface.

## ✨ Features

- **⚡ FPS Boost** - Optimize frame rates with carefully tuned FastFlags
- **🎨 Graphics Enhancement** - Improve visual quality with advanced rendering flags
- **🌐 Network Optimization** - Reduce latency and improve connection stability
- **🔧 Profile System** - Save and load custom presets for different scenarios
- **📁 Import/Export** - Share configurations via JSON import/export
- **🔍 Smart Detection** - Automatically detects Roblox installation
- **🎭 Theme System** - Multiple premium themes (Dark, Light, Cyberpunk, Midnight)
- **📝 Real-time Logs** - Monitor all changes with detailed logging
- **💾 Auto Backup** - Automatic backups before applying changes
- **🔒 JSON Validation** - Ensures configuration integrity

## 🏗️ Architecture

```
Wavestrap/
├── Core/              # Core functionality
│   ├── RobloxDetector
│   └── FileOperations
├── FastFlags/         # FastFlags management
│   ├── FastFlagsManager
│   └── FastFlagsValidator
├── Profiles/          # Profile/preset management
│   └── ProfileManager
├── Themes/            # Theme management
│   └── ThemeManager
├── Utils/             # Utilities
│   └── Logger
├── UI/                # User interface
│   ├── MainWindow
│   ├── Sidebar
│   ├── FastFlagsEditor
│   ├── NotificationWidget
│   └── SplashScreen
└── main.cpp           # Application entry point
```

## 🛠️ Tech Stack

- **C++17** - High-performance native code
- **Qt6** - Modern cross-platform UI framework
- **CMake** - Professional build system
- **JSON** - Flexible configuration format

## 📋 Requirements

- Windows 10/11
- Visual Studio 2019 or later (with C++ support)
- Qt6 (6.2 or later)
- CMake (3.16 or later)
- CMake Generator (Visual Studio or Ninja)

## 🔧 Build Instructions

### 1. Install Qt6

Download and install Qt6 from the official website:
```
https://www.qt.io/download-qt-installer
```

Or use a package manager:
```bash
# Using vcpkg
vcpkg install qt6

# Using conan
conan install qt/6.2.0@
```

### 2. Set Environment Variables

Set the following environment variables:
```bash
set CMAKE_PREFIX_PATH=C:\Qt\6.2.0\msvc2019_64
set PATH=%PATH%;C:\Qt\6.2.0\msvc2019_64\bin
```

### 3. Build with CMake

```bash
# Create build directory
mkdir build
cd build

# Configure with CMake
cmake .. -G "Visual Studio 16 2019" -A x64

# Build
cmake --build . --config Release

# Or build directly
cmake --build . --config Release --target WavestrapFastFlags
```

### 4. Alternative: Build with Qt Creator

1. Open Qt Creator
2. File → Open File or Project
3. Select `CMakeLists.txt`
4. Configure the project
5. Build and Run

## 📦 Deployment

### Creating a Standalone Executable

```bash
# Build in Release mode
cmake --build . --config Release

# Use windeployqt to bundle Qt dependencies
windeployqt Release/WavestrapFastFlags.exe

# The executable and dependencies will be in the Release folder
```

### Creating an Installer

Use NSIS or Inno Setup to create an installer:
```bash
# Example with Inno Setup
iscc installer_script.iss
```

## 🚀 Usage

### First Launch

1. Run `WavestrapFastFlags.exe`
2. The application will automatically detect your Roblox installation
3. Browse FastFlags by category (FPS Boost, Graphics, Network, etc.)
4. Enable/disable flags as needed
5. Click "Apply Flags" to save changes

### Creating Profiles

1. Configure your desired flags
2. Click "Save Preset"
3. Enter a name and description
4. Your preset is saved and can be loaded anytime

### Importing/Exporting

- **Export**: Click "Export" to save your current configuration as JSON
- **Import**: Click "Import" to load a previously saved JSON configuration

### Changing Themes

Click "Change Theme" in the sidebar to cycle through available themes:
- Dark (default)
- Light
- Cyberpunk
- Midnight

## 🔒 Security

- All changes are automatically backed up before applying
- JSON validation ensures configuration integrity
- No external dependencies or network connections required
- Runs entirely locally on your machine

## 🐛 Troubleshooting

### Roblox Not Detected

If Roblox is not automatically detected:
1. Ensure Roblox is properly installed
2. Check that you're using the Microsoft Store or standard version
3. Manually specify the Roblox installation path in settings

### Flags Not Applying

1. Ensure Roblox is closed before applying flags
2. Check that you have write permissions to the Roblox directory
3. Verify the FastFlags file path is correct
4. Check the logs for error messages

### Application Won't Start

1. Ensure Qt6 DLLs are in the same directory as the executable
2. Run the application as Administrator
3. Check Windows Event Viewer for crash logs
4. Verify all dependencies are installed

## 📝 Development

### Adding New Flags

Edit `FastFlags/FastFlagsManager.cpp` and add flags to the `initializeDefaultFlags()` method:

```cpp
m_flags["FFlagNewFeature"] = {
    "FFlagNewFeature",
    "True",
    FlagCategory::Experimental,
    "Description of the flag",
    false
};
```

### Adding New Themes

Edit `Themes/ThemeManager.cpp` and add the theme to the `getThemeColors()` method:

```cpp
case Theme::NewTheme:
    colors.background = QColor(...);
    colors.surface = QColor(...);
    // ... set all colors
    break;
```

## 🤝 Contributing

Contributions are welcome! Please follow these guidelines:

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Test thoroughly
5. Submit a pull request

## 📄 License

This project is provided as-is for educational purposes. Please respect Roblox's Terms of Service when using FastFlags.

## 🙏 Acknowledgments

- Qt6 development team for the amazing framework
- Roblox community for FastFlags research
- All contributors and testers

## 📞 Support

For issues, questions, or suggestions:
- Open an issue on GitHub
- Join our Discord community
- Contact support via email

## 🎯 Roadmap

- [ ] Auto-update system
- [ ] Cloud sync for profiles
- [ ] Advanced flag search with filters
- [ ] Flag performance benchmarks
- [ ] Community flag presets
- [ ] Linux and macOS support
- [ ] Mobile companion app

---

**Built with ❤️ using C++ and Qt6 for the Roblox community**
