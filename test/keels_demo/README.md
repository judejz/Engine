## 示例工程使用方法

### 使用keels命令行工具补充缺失文件
该工程仅包含cj-ui的源码部分，剩余部分依赖用户配置的环境变量，需要用户自己使用keels命令行工具创建。

先运行`doctor`命令确保环境已经配置完成。其中`PATH_TO_KEELS_SDK`是keels-sdk的路径，`VERSION`是keels-sdk的版本号。
```bash
// windows
%PATH_TO_KEELS_SDK%/cjmp-sdk-%VERSION%/cjmp-tools/keels.bat doctor -v

// linux/macos
${PATH_TO_KEELS_SDK}/cjmp-sdk-${VERSION}/cjmp-tools/keels.sh doctor -v
```

随后在当前目录运行`create`命令补充缺失的文件

```bash
// windows
%PATH_TO_KEELS_SDK%/cjmp-sdk-%VERSION%/cjmp-tools/keels.bat create .

// linux/macos
${PATH_TO_KEELS_SDK}/cjmp-sdk-${VERSION}/cjmp-tools/keels.sh create .
```

运行过程中会打印如下`warning`信息，请忽略
```
Folder xxx exists. Repair it by adding the missing folders and fils. But will not overwrite existing files.
```

如果您不想影响当前git仓库，也可以将keels_demo工程拷贝到其他目录，然后在该目录下运行上述命令。


### 编译构建运行

在使用`create`命令补充缺失文件后，可以直接使用命令行工具编译apk/hap包。
```bash
// windows
%PATH_TO_KEELS_SDK%/cjmp-sdk-%VERSION%/cjmp-tools/keels.bat build hap --release // 编译release版本的hap，也支持--debug
%PATH_TO_KEELS_SDK%/cjmp-sdk-%VERSION%/cjmp-tools/keels.bat build apk --debug   // 编译debug版本的apk，也支持--release

// linux/macos
${PATH_TO_KEELS_SDK}/cjmp-sdk-${VERSION}/cjmp-tools/keels.sh build hap --release // 编译release版本的hap，也支持--debug
${PATH_TO_KEELS_SDK}/cjmp-sdk-${VERSION}/cjmp-tools/keels.sh build apk --debug   // 编译debug版本的apk，也支持--release
```

如果当前电脑有连接的手机，也可以直接运行`run`命令，命令行会构建对应应用安装包并安装到手机运行。
```bash
// windows
%PATH_TO_KEELS_SDK%/cjmp-sdk-%VERSION%/cjmp-tools/keels.bat devices             // 列出当前可用的设备列表
%PATH_TO_KEELS_SDK%/cjmp-sdk-%VERSION%/cjmp-tools/keels.bat run -d {device_id}  // 应用程序推包到手机

// linux/macos
${PATH_TO_KEELS_SDK}/cjmp-sdk-${VERSION}/cjmp-tools/keels.sh devices             // 列出当前可用的设备列表
${PATH_TO_KEELS_SDK}/cjmp-sdk-${VERSION}/cjmp-tools/keels.sh run -d {device_id}  // 应用程序推包到手机
```

该示例应用会显示 `hello keels` 的黑色文本在手机。
