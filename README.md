## engine编译
除了统一构建入口之外，开发者可以单独在仓内进行构建。2者本质上调用的构建命令是一样的。
1.  进入engine仓根目录，执行预编译命令，会下载编译所需依赖：

```shell
./build/prebuilts_download.sh --build-keels -skip-ssl
```

预构建会下载相关依赖工具，此过程一般只需要**执行一次**。
![image.png](https://raw.gitcode.com/user-images/assets/4534678/42a1a688-1b3c-4597-9085-e57b30337211/image.png 'image.png')
![image.png](https://raw.gitcode.com/user-images/assets/4534678/7504b45b-fa54-48ba-828a-e4320f3046b0/image.png 'image.png')

2.  编译engine仓：

```shell
./build.sh --product-name keels --target-os android --runtime-mode=[release|debug|profile]
```

若中途报错，根据提示安装缺失的依赖，重新执行编译命令。编译成功后如下图所示：
![image.png](https://raw.gitcode.com/user-images/assets/4534678/d11345b5-413d-470d-a31c-9eb9125dc843/image.png 'image.png')

3.  编译产物
```
engine/out/keels/aosp_clang_arm64_release/arkui/keels/libkeels_android.so
engine/out/keels/aosp_clang_arm64_release/plugins/hilog/libhilog.so
```
