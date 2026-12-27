# Bookstore GUI 系统安装手册

## 仅使用

确认你正在使用 Windows 10/11 电脑，并确保安装有 Microsoft Visual C++ v14 Redistributable。（通常已经配有，即你不需要安装任何环境。）

从 Github Release 页面下载最新的二进制文件。放在一个文件夹中，运行该 exe 即可。

如果你正在使用更低版本的 Windows 系统，需要重新构建，通常需要安装 Visual Studio 2022 及更低版本，并对项目 slnx 和 vcxproj 进行修改。若回退到 v142 ，理论可最低支持 xp 系统。

## 从源码构建

安装 Visual Studio 2026 ，然后：

选择“ 使用 C++ 的桌面开发 ”，并在单个组件中安装“ C++ MFC for x64/x86 （最新 MSVC） ”，然后打开 BookstoreGUI.slnx 解决方案即可。

或者：直接打开项目文件，安装程序会自动帮你配置需要的环境。

注意，此操作需要安装 Windows SDK 等重量级组件，若你的电脑上没有安装，则预计会消耗大量时间和存储空间。
