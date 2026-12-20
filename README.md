本工作区并非自举，目录内的ccb.config并不适用，可用cmake构建
自举流程：
1、cmake构建得到ccb二进制
2、新建空目录，在新目录运行ccb init
3、将src目录复制到新目录
4、在新目录运行ccb auto --run

ccb运行时将在~/.config/ccb 目录下生成全局配置
