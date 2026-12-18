# 任务分析及执行报告

## 一、小组人员及分工

小组成员：
2510321406 25软件4班 汤欣雨
2510321407 25软件4班 张芷兰
2510321410 25软件4班 龙佳杞

| 成员 | 任务分工 | 具体任务情况 |
| ---- | ---- | ---- |
| 汤欣雨 | 程序基础设计 | 搭建Raylib项目框架，实现游戏窗口创建和图片资源加载，渲染地图；初始化游戏玩家并放置在起点，搭建游戏主循环 |
| 汤欣雨 | 最短路径功能 | 利用BFS算法（即广度优先遍历算法）来获取从玩家当前位置到终点的最短路径 |
| 汤欣雨 | 完整游戏流程功能 | 在迷宫地图基础上添加游戏主页（含开始游戏、游戏说明、退出游戏）和玩家胜利和失败后的结算画面 |
| 汤欣雨 | 随机地图功能 | 利用广度优先遍历算法、递归回溯和深度优先递归算法实现随机地图生成功能，生成一个迷宫文本用于绘制迷宫地图 |
| 张芷兰 | 地图中高级地块功能 | 实现草地、岩浆的条件判断与在地图上随机某一处分布的功能 |
| 张芷兰 | 护盾获取功能 | 实现护盾道具拾取、次数管理、消耗判断，绘制护盾贴图和玩家光环动画 |
| 龙佳杞 | 怪兽功能 | 使用Dijkstra算法（即迪杰斯特拉算法实现怪物跟踪玩家，完成怪物生成、移动与抓捕功能） |
| 龙佳杞 | 加速药水功能 | 实现加速药水随机生成、拾取判定、加速计时以及结束后定时刷新药水的功能 |
| 全体成员 | 任务分析 | 梳理迷宫游戏需求，即用Raylib完成本项目，划分游戏功能模块，基础功能有迷宫创建、玩家创建和移动以及最短路径提示，此基础上实现完整游戏流程、特殊地块、怪物、随机迷宫以及加速药水和护盾功能，采用模块化设计小组协作分工完成 |
| 全体成员 | 资料收集 | 收集Raylib图形库文档、C++基础语法参考、游戏有限状态机、随机迷宫生成、最短路径寻找算法和数据结构等相关资料 |
| 全体成员 | 撰写分析报告初稿 | 梳理游戏功能需求，划分各个模块并确定整体技术的分工以及完成每一模块大致所耗时间，完成方案初稿 |
| 全体成员 | 测试与错误修正 | 针对游戏各功能模块开展测试，根据程序运行效果查找、修复漏洞，调整怪物、地形相关参数，平衡通关难度，完善游戏体验 |
| 全体成员 | 完善分析与执行报告 | 根据项目完成情况，补充报告里分工的具体情况、游戏任务分析情况以及项目执行日志，将分析与执行报告整理的更加美观 |
| 全体成员 | 答辩幻灯片制作 | 成员共同商议答辩思路，规划PPT的结构，分工制作答辩幻灯片，整理项目功能情况 |
| 各自完成 | 实验报告撰写 | 各自梳理所负责模块代码逻辑，独立完成个人实验报告撰写 |

## 二、任务分析

题目：迷宫游戏

1. 程序基础设计
任务难点：
（1）图片资源加载顺序难以控制，加载失败会导致地图绘制异常
（2）玩家起点是否对齐网格，是否成功判断格子能否通行
（3）主循环逻辑容易混乱，造成移动错误或画面卡顿
实现方案：
（1）调整代码执行顺序，在游戏窗口初始化后与进入主循环前统一加载处所有贴图资源
（2）读取地图文本文件，找到玩家起点坐标通过下标换算坐标对其网格，检验格子通行性
（3）主循环内先执行状态更新逻辑，再统一渲染所有元素
使用的数据结构：
（1）数组、哈希表（存放瓦片贴图）
（2）二维数组（记录每个格子类型）
（3）自定义结构体（保存玩家、地图信息）
2. 最短路径功能
任务难点：
（1）BFS算法进行遍历时正确判断通行格子（墙和岩浆地块不可通行）
（2）前驱信息能否正确记录，回溯路径时顺序正确
实现方案：
（1）在格子入队前利用地形检验函数来筛选合法格子实现入队
（2）在遍历过程中保存前驱方向，找到终点后反向回溯路径，在反转得到起点到终点的路径顺序
使用的数据结构：
（1）广度优先遍历算法和队列
（2）二维数组和vector容器
3. 完整游戏流程功能
任务难点：
（1）游戏界面切换时容易混乱，且游戏状态容易混乱
（2）游戏的失败原因有两个，容易出现判断混乱情况
（3）切换到游玩时重新生成迷宫，新角色、新地图、新最短路径等清空
实现方案：
（1）使用枚举来定义游戏有限状态机，各分支绘画对应的界面
（2）实时检查怪物碰撞、触碰岩浆次数，设置对应提示
（3）开始新对局时重置迷宫、角色，清空寻路路径
使用的数据结构：
（1）enum和游戏swith有限状态机
（2）结构体和if判断语句
（3）自定义结构体和vector

4. 随机地图功能：
任务难点：
（1）DFS算法（即深度优先递归遍历算法）挖墙容易生成单一直达终点的路径，缺少备选通路
（2）随机生成的迷宫地图可能存在起点到终点不连通的情况
（3）在随机放置草地、岩浆、护盾的地块时容易破坏地图路径的连通性
实现方案：
（1）先利用深度优先递归遍历算法生成基础迷宫，再在生成地图文件的代码里增加循环随机破墙功能，增加通路
（2）先实现利用广度优先算法检验地图的连通性，再利用循环逻辑来判断，如果不连通就重生成，直到连通为止
（3）利用双重for按概率生成特殊地块，然后再利用检验地图连通性的函数进行检验，如果成功则输出迷宫文件
使用的数据结构：
（1）深度优先递归遍历算法、随机数生成器
（2）广度优先遍历算法、队列、循环
（3）广度优先遍历算法、随机数生成器

4. 高级地块功能：
任务难点：
（1）角色在地块上时，效果按帧重复触发，导致伤害次数快速累加、减速状态判定异常
（2）草地减速若直接修改基础移动速度，离开草地后难以准确还原
（3）怪物移动需受地块类型约束
实现方案：
（1）引入地块变化判定与计时控制，仅在角色所在格子发生变化时执行一次结算；受击后设定无敌时间，在此期间忽略同类伤害
（2）采用速度系数，每帧位移由基础速度乘以该系数得到，进入草地时置为三分之一，离开后恢复为一
（3）在怪物更新位移前查询其所在格类型，属于草地则跳过本帧移动
使用的数据结构：
（1）枚举类型、二维数组vector、浮点计时变量
（2）浮点型速度系数、枚举类型
（3）二维数组按行列下标查询怪物所在格，枚举类型用于判断是否为草地

4. 护盾获取功能：
任务难点：
（1）护盾需支持累积并设有上限，采用直接赋值会使新值覆盖原值（2）道具被拾取后仍保留于地图数据中，可被重复获取（3）护盾剩余量需直观反馈，且提示位置须与角色移动保持同步
实现方案：
（1）拾取前先判断当前值是否已达上限，未达上限再执行累加（2）拾取后将该格地块类型修改为普通地面（3）以角色实时坐标为中心绘制多层光环，随剩余量显示或隐藏
使用的数据结构：
（1）整型变量保存护盾值，整型常量保存上限值（2）枚举类型、vector容器（3）自定义坐标结构体

4. 怪兽功能：
任务难点：
（1）组内原有寻路只按步数扩展，分不出草地、熔岩的通行代价差别，怪物会直接踩熔岩抄近道
（2）玩家每帧都在动，路径只在开局算一次会立刻失效，每帧都重算又开销太大、动作发飘
（3）出生点若随机，可能贴脸玩家或落进墙体
（4）抓人若要求两者格子坐标完全相等，相邻时擦边不判负
实现方案：
（1）改用带权最短路：每格代价由地形代价函数给出，墙返回-1表示不可通行，其余按代价累加取最小
（2）设固定步进间隔1.0秒，计时器到点才重算一次路径，且一次只走一步
（3）出生点从起点做广度优先遍历，只在可走地块中挑步数最远的一格
（4）判负改为比较两者像素中心距离，小于24像素（约一格）即判定被抓
使用的数据结构：
（1）二维数组、回溯
（2）优先队列
（3）枚举、结构体
4. 加速药水功能：
任务难点：
（1）随机刷新可能落在墙体、熔岩上，或紧贴起点，开局就能白拿
（2）加速是临时状态，若直接改基础移动速度，到点后无法准确还原
（3）效果结束后若立刻重新刷新，药水等于常驻
（4）需区分"在场/已被喝掉"，否则同一瓶会被反复拾取
实现方案：
（1）刷新时只在可行地块（地面、草地）中随机采样，并限制与起点的曼哈顿距离不小于4格，最多尝试300次
（2）不改基础速度，改用速度倍率：喝下时置为 2，效果结束后置回1，每帧位移由基础速度乘倍率得到
（3）把"效果持续6秒"和"喝掉8秒后重生"拆成两段计时，效果结束才开始重生倒计时
（4）用布尔量标记药水是否在场，拾取后置为不在场并停止绘制，重生时才重新置位
使用的数据结构：
（1）结构体、布尔变量
（2）浮点变量
（3）枚举、二维数组
（4）布尔变量

## 三、进度计划

```mermaid
gantt
    title 迷宫游戏 计划进度
    dateFormat  YYYY-MM-DD
    axisFormat  %m/%d
    section 任务分析
        所有成员 : analysis, 2026-10-19, 4d
    section 资料收集
        所有成员 : collection, after analysis, 3d
    section 撰写分析报告初稿
        汤欣雨 : report, after collection, 2d
    section 总体框架实现
        汤欣雨（基础框架）: main, after report, 7d
    section 模块实现
        张芷兰（高级地块+护盾） : module1, after main, 21d
        龙佳杞（怪物+加速药水） : module2, after main, 21d
        汤欣雨（完整游戏流程+随机迷宫） : module3, after main, 28d
    section 测试与错误修正
        所有成员 : test, after module1, 10d
    section 制作答辩幻灯片
        所有成员 : ppt, after test, 7d
    section 完善分析与执行报告
        所有成员 : final_report, after test, 2d
    section 撰写实现报告
        各自完成 : personal_report, after test, 7d
```


## 四、项目执行日志

### 用户名表：
姓名 | Git用户名
---|---
汤欣雨| yuyul-T
张芷兰| zzlan-12
龙佳杞| longzzy2


### Git日志：
```bash
* commit 4eddd6fff127e631ee6dcb8d2924e1431f9a956f
| Author: yuyul-T <2663769522@qq.com>
| Date:   Fri Dec 18 00:11:59 2026 +0800
| 
|     修改
|   
*   commit ff2b02c81e44bb23936b16324b44bb262020dda3
|\  Merge: 4206071 cfd6397
| | Author: yuyul-T <2663769522@qq.com>
| | Date:   Thu Dec 17 22:41:26 2026 +0800
| | 
| |     Merge branch 'main' of https://github.com/yuyul-T/maze
| | 
| * commit cfd6397798f60ec0d1643ad49297733cd8a42e16
| | Author: zzlan-12 <862623948@qq.com>
| | Date:   Thu Dec 17 22:25:04 2026 +0800
| | 
| |     Update defense.pptx
| | 
| * commit 1dac651749dac1133ca633e17637f7975bbd3bbf
| | Author: zzlan-12 <862623948@qq.com>
| | Date:   Wed Dec 16 20:02:56 2026 +0800
| | 
| |     Update defense.pptx
| | 
* | commit 4206071830d0e2730b0b54bef914e89c20b3eccd
|/  Author: yuyul-T <2663769522@qq.com>
|   Date:   Thu Dec 17 22:24:10 2026 +0800
|   
|       修改
| 
* commit 93db6658f087518f0d1cf6f44f91c77a29cfaab0
| Author: yuyul-T <2663769522@qq.com>
| Date:   Wed Dec 16 17:59:02 2026 +0800
| 
|     ppt修改
| 
* commit 6a4c349f69372ebad634268c6175bdc4e4a1e76d
| Author: zzlan-12 <862623948@qq.com>
| Date:   Tue Dec 15 17:42:55 2026 +0800
| 
|     Update defense.pptx
|   
*   commit 5edc4334c0b3eeaa185de239784d7f7f985179d2
|\  Merge: 101fbf3 76c1d6e
| | Author: yuyul-T <2663769522@qq.com>
| | Date:   Tue Dec 15 17:36:42 2026 +0800
| | 
| |     Merge branch 'main' of https://github.com/yuyul-T/maze
| | 
| * commit 76c1d6ee1df24d792531c757fb84672caef86317
| | Author: zzlan-12 <862623948@qq.com>
| | Date:   Tue Dec 15 17:07:21 2026 +0800
| | 
| |     Delete ~$defense.pptx
| | 
| * commit 3346423f5a148ba0e1ba74e384e22e7dd8f06525
| | Author: zzlan-12 <862623948@qq.com>
| | Date:   Tue Dec 15 17:00:39 2026 +0800
| | 
| |     Create ~$defense.pptx
| | 
| * commit 872fed7c37fac524eeceab360c1da0eea8f06ff9
| | Author: zzlan-12 <862623948@qq.com>
| | Date:   Tue Dec 15 17:00:35 2026 +0800
| | 
| |     Update defense.pptx
| | 
| * commit 14cc8eff058c2cd29360ca864602a64487c3bdbc
| | Author: zzlan-12 <862623948@qq.com>
| | Date:   Tue Dec 15 15:32:55 2026 +0800
| | 
| |     Delete ~$defense.pptx
| |   
| *   commit 1afdf9fb80a5daa76f118b0404cb2de8e6dc13dd
| |\  Merge: 35474c3 ca10de8
| | | Author: zzlan-12 <862623948@qq.com>
| | | Date:   Tue Dec 15 15:32:14 2026 +0800
| | | 
| | |     Merge origin/main into main
| | | 
| | * commit ca10de87612a0be14287516a3339554ef9c553f0
| | | Author: longzzy2 <1351316885@qq.com>
| | | Date:   Tue Dec 15 15:10:43 2026 +0800
| | | 
| | |     Update defense.pptx
| | | 
| * | commit 35474c3a6924018c833e72df82098d0091483a4d
| | | Author: zzlan-12 <862623948@qq.com>
| | | Date:   Tue Dec 15 15:19:30 2026 +0800
| | | 
| | |     Update defense.pptx
| | | 
| * | commit bc46bd1c85fb4b2b55c8e05b716d7fa5d0a6dc4f
| | | Author: zzlan-12 <862623948@qq.com>
| | | Date:   Tue Dec 15 15:19:26 2026 +0800
| | | 
| | |     Update ~$defense.pptx
| | | 
* | | commit 101fbf3e831d8ff2c333e0213cf81126f6c78513
| |/  Author: yuyul-T <2663769522@qq.com>
|/|   Date:   Tue Dec 15 17:33:52 2026 +0800
| |   
| |       ppt修改
| |   
* |   commit e78cdaf257d15f3837b7bce37be7fab4b66c731d
|\ \  Merge: 74a3d2f bf28def
| | | Author: yuyul-T <2663769522@qq.com>
| | | Date:   Tue Dec 15 14:26:33 2026 +0800
| | | 
| | |     Merge branch 'main' of https://github.com/yuyul-T/maze
| | | 
| * | commit bf28defe3a312a74a11628116647186a570140eb
| |\| Merge: 09b5ee9 98433c4
| | | Author: longzzy2 <1351316885@qq.com>
| | | Date:   Tue Dec 15 14:21:15 2026 +0800
| | | 
| | |     Merge branch 'main' of https://github.com/yuyul-T/maze
| | | 
| * | commit 09b5ee948cb63396c43222416de3ee6b4b1a8479
| | | Author: longzzy2 <1351316885@qq.com>
| | | Date:   Tue Dec 15 14:18:34 2026 +0800
| | | 
| | |     Update Task Analysis and Execution Report.md
| | | 
* | | commit 74a3d2f8dbbcb0cf4eb652f2ffcf6e62034f663d
| |/  Author: yuyul-T <2663769522@qq.com>
|/|   Date:   Tue Dec 15 14:26:06 2026 +0800
| |   
| |       分析报告、ppt
| | 
* | commit 98433c406298812761017f63b3ab18662bf733c5
|/  Author: yuyul-T <2663769522@qq.com>
|   Date:   Tue Dec 15 14:04:47 2026 +0800
|   
|       分析报告和ppt
| 
* commit 9c3b947d637858ce3986264bd60fe56d0aa3f023
| Author: zzlan-12 <862623948@qq.com>
| Date:   Mon Dec 14 22:42:13 2026 +0800
| 
|     Update Task Analysis and Execution Report.md
| 
* commit 37474d076bd47751989db07da6d9679d6c4b2769
| Author: yuyul-T <2663769522@qq.com>
| Date:   Mon Dec 14 21:39:14 2026 +0800
| 
|     任务分析报告
| 
* commit ee446705f33dc451076f2f0a107a7102bfaa8b8e
| Author: yuyul-T <2663769522@qq.com>
| Date:   Mon Dec 14 14:17:54 2026 +0800
| 
|     迷宫代码修改调整
| 
* commit a3ff221aedcc6c0309d8284e5c01a948f35b611c
| Author: yuyul-T <2663769522@qq.com>
| Date:   Sun Dec 13 11:23:00 2026 +0800
| 
|     代码修改调整
| 
* commit 80f506bb04aec03bac4337c65a6daef41e4b1b2a
| Author: yuyul-T <2663769522@qq.com>
| Date:   Sat Dec 12 13:33:40 2026 +0800
| 
|     怪兽机制修改
| 
* commit c0ab24e10af4950709bc47d86e3a36e73a651e41
| Author: yuyul-T <2663769522@qq.com>
| Date:   Sat Dec 12 01:49:35 2026 +0800
| 
|     地图模块修改
| 
* commit 2d50945d3aa935f84dcbbd2c8f8f4b55779e4a90
| Author: yuyul-T <2663769522@qq.com>
| Date:   Sat Dec 12 01:33:25 2026 +0800
| 
|     迷宫游戏完整流程和界面的调整
| 
* commit 23a503b860072ed9f4b2d56ac4a06bce614c74bb
| Author: yuyul-T <2663769522@qq.com>
| Date:   Fri Dec 11 23:44:40 2026 +0800
| 
|     模块代码查看与顺序调整
| 
* commit 8c08235368157e7541d2b01619b0eefa605c98e0
| Author: yuyul-T <2663769522@qq.com>
| Date:   Fri Dec 11 14:16:53 2026 +0800
| 
|     各个模块的调整
|   
*   commit 7cbcdbe772267e03ed67e073bf2916b83840c6bb
|\  Merge: 25a635d 949fd80
| | Author: longzzy2 <1351316885@qq.com>
| | Date:   Tue Dec 1 19:54:11 2026 +0800
| | 
| |     Merge origin/main: 合并组员护盾/草地/熔岩功能，统一地块枚举编码
| |     
| |     1) 地块枚举与任务书对齐：START=-1 END=-2 FLOOR=0 WALL=1 GRASS=2 LAVA=3，护盾占 SHIELD=4
| |     2) main.cpp: 保留怪物追踪 + 加速药水，同时接入护盾光环、Shield/Lava HUD、熔岩二次判负
| |     3) player: speedScale(草地) 与 speed_multiplier(药水) 相乘生效
| |     4) assets/maze0.txt 旧编码 4/5/6 统一改为 2/3/4
| | 
| * commit 949fd80a72ca9c59fd2fc743c09b03c9a6a4800f
| | Author: zzlan-12 <862623948@qq.com>
| | Date:   Tue Dec 1 11:41:57 2026 +0800
| | 
| |     Update player.cpp
| | 
| * commit 82da7a0cc691c714d6e73bafc4cc24a89ec0b75c
| | Author: zzlan-12 <862623948@qq.com>
| | Date:   Tue Dec 1 11:19:41 2026 +0800
| | 
| |     Update maze.cpp
| | 
| * commit 3e65de8d4d5753cf8686cd89079519837cc4566c
| | Author: zzlan-12 <862623948@qq.com>
| | Date:   Tue Dec 1 11:00:09 2026 +0800
| | 
| |     Update main.cpp
| | 
| * commit f730bac4bb7a71562c528a47ee2634063750d16d
| | Author: zzlan-12 <862623948@qq.com>
| | Date:   Tue Dec 1 10:41:49 2026 +0800
| | 
| |     Update main.cpp
| |   
| *   commit a1bc08696a87fb1fb9c081bb90d0dcbd781563b6
| |\  Merge: 2238cef b6321f9
| | | Author: zzlan-12 <862623948@qq.com>
| | | Date:   Tue Dec 1 10:35:41 2026 +0800
| | | 
| | |     Merge branch 'advanced-plot-features'
| | | 
| | * commit b6321f9d3944eae7f15ac6f5258e4e5237cb5daf
| | | Author: zzlan-12 <862623948@qq.com>
| | | Date:   Tue Dec 1 10:22:17 2026 +0800
| | | 
| | |     Update maze0.txt
| | | 
| | * commit 77bafcb4e610ed066e6b4c89831e7c255716ccfb
| | | Author: zzlan-12 <862623948@qq.com>
| | | Date:   Tue Dec 1 10:22:14 2026 +0800
| | | 
| | |     Update player.h
| | | 
| | * commit b087256a6904d522d2bfe249ed105a5ff82140d4
| | | Author: zzlan-12 <862623948@qq.com>
| | | Date:   Tue Dec 1 10:22:10 2026 +0800
| | | 
| | |     Update player.cpp
| | | 
| | * commit ba785f70a7b89984153288df232ea8ba3ba6edae
| | | Author: zzlan-12 <862623948@qq.com>
| | | Date:   Tue Dec 1 10:22:06 2026 +0800
| | | 
| | |     Update maze.h
| | | 
| | * commit d13484a741f52d1bed8cc8bca217b9640c4d38ef
| | | Author: zzlan-12 <862623948@qq.com>
| | | Date:   Tue Dec 1 10:22:01 2026 +0800
| | | 
| | |     Update maze.cpp
| | | 
| | * commit fbc60b8c680732e01629024c8fe0a4ae4d4b5797
| | | Author: zzlan-12 <862623948@qq.com>
| | | Date:   Tue Dec 1 10:21:52 2026 +0800
| | | 
| | |     Update main.cpp
| | | 
| | * commit 6e45d35994b395cb73677cfd2d3c1414253b7584
| | | Author: zzlan-12 <862623948@qq.com>
| | | Date:   Tue Dec 1 10:21:25 2026 +0800
| | | 
| | |     Create shield.png
| | | 
* | | commit 25a635d11ba2df5cc0858ec3b93f4abccdad7edd
| | | Author: longzzy2 <1351316885@qq.com>
| | | Date:   Mon Nov 30 15:56:05 2026 +0800
| | | 
| | |     新增加速药水模块（速度 ×2 / 持续 6 秒）
| | |     
| | |     - 新增 potion.h / potion.cpp：药水在可走空地随机刷新（离小人至少 4 格），同一时刻只存在一瓶
| | |     
| | |     - 拾取后 6 秒内移动速度 ×2，状态栏显示剩余时间；效果结束 8 秒后重新刷新
| | |     
| | |     - Player 增加 speed_multiplier 速度倍率接口，加速期间 walk_update 按倍率移动
| | |     
| | |     - main.cpp 接入药水的更新与绘制；CMakeLists.txt 加入 potion 源文件
| | | 
* | | commit dfca2ca0cb0dc58ed3ccaaa46b9ebdbf087e731b
| | | Author: longzzy2 <1351316885@qq.com>
| | | Date:   Mon Nov 30 15:53:38 2026 +0800
| | | 
| | |     新增怪物追踪模块（Dijkstra 带权最短路）
| | |     
| | |     - 新增 monster.h / monster.cpp：Monster 类，每 0.7 秒沿到小人的最短路径走一格
| | |     
| | |     - WeightedShortestPath：优先队列 + dist/prev 数组实现 Dijkstra，普通地块代价 1、草地 3、熔岩 1000、墙不可走
| | |     
| | |     - 出生点选择离小人起点最远的可走格；被抓到进入 GAME OVER 失败界面
| | |     
| | |     - CMakeLists.txt 加入 monster 源文件
| | | 
* | | commit de3cfd7109ce80be118f93eaa619b6cdcee14f88
|/ /  Author: longzzy2 <1351316885@qq.com>
| |   Date:   Mon Nov 30 15:19:49 2026 +0800
| |   
| |       修复地块编码与任务书格式不一致的问题
| |       
| |       - maze.h 的 TileType 改为任务书规定：-1起点、-2终点、0地面、1墙、2草地、3熔岩
| |       
| |       - 随机迷宫生成器按枚举常量写出，自动恢复为任务书格式
| |       
| |       - 验证：assets/maze0.txt 可正确读取（起点(1,1)、终点(17,18)、无无法识别地块）
| | 
* | commit 2238cef9c50850bdbd3956142f0237acc0bcc3b6
| | Author: yuyul-T <2663769522@qq.com>
| | Date:   Sun Nov 29 00:56:48 2026 +0800
| | 
| |     随机生成迷宫功能和游戏人物移动bug修改
| | 
* | commit 982fc0d0623d24ae940199f986c958ca68b98250
| | Author: yuyul-T <2663769522@qq.com>
| | Date:   Fri Nov 27 18:35:01 2026 +0800
| | 
| |     生成随机迷宫功能第一个版本
| | 
* | commit 7e0f366a3de311e4e8691c0d28d02afc840ce34b
| | Author: yuyul-T <2663769522@qq.com>
| | Date:   Wed Nov 25 18:23:23 2026 +0800
| | 
| |     完整游戏流程的更新
| | 
* | commit 17d4e0bd88dc3f3c8f950e1bcdc148fb0b819488
| | Author: yuyul-T <2663769522@qq.com>
| | Date:   Fri Nov 20 00:49:24 2026 +0800
| | 
| |     忽略迷宫地图文件
| | 
* | commit 5fc5acd807a40f9f62ff52b207448341d535175d
|\| Merge: 8d124fd 93ad58a
| | Author: yuyul-T <2663769522@qq.com>
| | Date:   Thu Nov 19 23:22:39 2026 +0800
| | 
| |     Merge branch 'main' of https://github.com/yuyul-T/maze
| | 
| * commit 93ad58a0708fcadd90f648cbd4363052bddfd2c6
| | Author: zzlan-12 <862623948@qq.com>
| | Date:   Thu Nov 19 13:13:00 2026 +0800
| | 
| |     Delete test.md
| | 
| * commit 24cc5be558b5582295b9901ba66bb20452a508c4
| | Author: zzlan-12 <862623948@qq.com>
| | Date:   Thu Nov 19 13:11:46 2026 +0800
| | 
| |     Create test.md
| | 
* | commit 8d124fd2785df7490396ad96f8898bd62d067ea5
|/  Author: yuyul-T <2663769522@qq.com>
|   Date:   Thu Nov 19 23:22:17 2026 +0800
|   
|       基础的完整游戏流程
| 
* commit 8c093daebda97862c97d0ed4541220b7a4fab97a
| Author: yuyul-T <2663769522@qq.com>
| Date:   Thu Nov 19 10:57:29 2026 +0800
| 
|     在原代码基础上进行的稍微修改
| 
* commit a333bd68629d66cca73d6c01c559cc771a323d90
| Author: yuyul-T <2663769522@qq.com>
| Date:   Thu Nov 19 09:34:59 2026 +0800
| 
|     Add files via upload
|     
|     一个只完成了基础任务的迷宫游戏
| 
* commit 093188167dc022c64964a6438b4ae040ca0db06a
  Author: yuyul-T <2663769522@qq.com>
  Date:   Thu Nov 19 09:28:20 2026 +0800
  
      Initial commit
```