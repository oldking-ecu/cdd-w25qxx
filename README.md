# cdd-w25qxx
    主仓：https://gitee.com/oldking-ecu
    镜像：https://github.com/oldking-ecu

#### 介绍

w25q系列flash存储器驱动

#### 软件架构


#### 使用说明

#### 1.配置
需要配置2个参数，1).配置spiid(mcu_hal提供的spi通道)；2).初始化是否对最后一个sector写入回读测试
具体可以参考user_demo中代码。
#### 2.使用
调用初始化后，Info中会记录初始化结果及flash大小等信息，然后调用下述代码进行读、写、擦。  
```c
uint8 W25Qxx_Read(uint8 ins, uint32 addr, void *rdData, uint32 size);
uint8 W25Qxx_Write(uint8 ins, uint32 addr, const void *wrData, uint32 size);
uint8 W25Qxx_Erase(uint8 ins, uint32 addr);
```

具体可以参考user_demo中代码。

#### 参与贡献

1.  Fork 本仓库
2.  新建 Feat_xxx 分支
3.  提交代码
4.  新建 Pull Request


#### 支持本项目

若这个项目帮到了你，不妨点个星标~，愿意的话也可以小额捐赠，感谢每一份认可~~


#### 捐赠者致谢

感谢以下朋友支持(按捐赠时间排序)
1. XXX
