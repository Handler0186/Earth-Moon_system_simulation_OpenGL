# 🌍 地月系统 OpenGL 实时仿真

**Earth–Moon System Simulation (OpenGL / C++)**

基于 C++、OpenGL 固定渲染管线与 freeglut 的实时天体仿真：太阳固定在原点，地球绕日公转并自转，月球绕地公转，配有银河背景、轨道线与实时光照。

> 仓库名为 `Earth-Moon_system_simulation_OpenGL`，工程内部名为 `SolarSystemPro`（窗口标题「太阳系」）。全部贴图来自 [Solar System Scope](https://www.solarsystemscope.com/textures/)（CC BY 4.0）。

![C++](https://img.shields.io/badge/C%2B%2B-11%2B-00599C?logo=cplusplus&logoColor=white)
![OpenGL](https://img.shields.io/badge/OpenGL-Legacy%20Fixed--Function-5586A4?logo=opengl&logoColor=white)
![Visual Studio](https://img.shields.io/badge/Visual%20Studio-2022%20(v143)-5C2D91?logo=visualstudio&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Windows%20x64-0078D6?logo=windows&logoColor=white)
![Textures](https://img.shields.io/badge/Textures-CC%20BY%204.0-2E7D32)

---

## 🎮 操作说明

| 按键 | 作用 | 实现 |
| :--- | :--- | :--- |
| `W` / `S` | 相机前移 / 后移 | `panZ ∓ 0.02` |
| `A` / `D` | 相机左移 / 右移 | `panX ∓ 0.02` |
| `Q` / `E` | 视线左转 / 右转 | `yawAngle ∓ 0.5°` |
| `↑` / `↓` | 视点上升 / 下降 | `panY ± 0.02` |
| `+` / `=` | 拉近 | `camRadius -= 0.5`（下限 `0.5`） |
| `-` / `_` | 拉远 | `camRadius += 0.5`（上限 `40`） |
| `R` | 重置视角 | 恢复初始机位 |

> WASD / 方向键 / QE 属于连续操作，由 `update()` 每帧读取按键状态实现；缩放与重置为一次性操作。未绑定 `Esc`，关闭窗口即可退出。

## 🚀 快速开始

**环境**：Windows 10/11 · Visual Studio 2022（工具集 `v143`）· freeglut（NuGet）· SOIL2（自备头文件与静态库）· OpenGL 2.1 固定管线。

1. **克隆并还原依赖**：用 VS 打开 `SolarSystemPro.sln`，右键解决方案 → **还原 NuGet 程序包**。
2. **准备 SOIL2**：编译 [SOIL2](https://github.com/SpartanJ/SOIL2)，准备好 `include/SOIL2/*.h` 与 `lib/soil2-debug.lib`。
3. **修改工程中的硬编码绝对路径**（不改必编译失败）：

| 配置项 | 原值 | 改为 |
| :--- | :--- | :--- |
| 附加包含目录 | `D:\Graphics\SOIL2\include` | 你的 SOIL2 include |
| 附加包含目录 | `D:\OpenGL\glad\include` | 删除（项目未用 GLAD） |
| 附加库目录 | `D:\Graphics\SOIL2\lib` | 你的 SOIL2 lib |
| 附加依赖项 | `soil2-debug.lib` | 你的库名 |
| 源文件 | `D:\OpenGL\glad\src\glad.c` | 删除该引用 |

4. **编译运行**：选择 **Debug \| x64** 按 `F5`（仅该配置声明了 SOIL2 的包含目录与库）。运行时工作目录为 `SolarSystemPro\`，贴图按相对路径 `assests/` 读取；脱离 VS 运行时请把 `Assests/` 复制到 exe 同目录。

> ⚠️ 目录名拼写为 `Assests`，代码中以小写 `assests/` 访问。Windows 不区分大小写可正常运行；移植到 Linux/macOS 需改名或改路径。

## 🪐 场景与参数

| 天体 | 半径 | 轨道半径 | 纹理 | 分段 | 绘制方式 |
| :--- | ---: | ---: | :--- | :--- | :--- |
| ☀️ 太阳 | `0.5` | 原点 | `2k_sun.jpg` | 36 × 18 | 关闭光照，自发光 |
| 🌍 地球 | `0.1` | `5.0`（绕日） | `2k_earth_daymap.jpg` | 24 × 12 | 受光，蓝色基色 |
| 🌕 月球 | `0.05` | `0.5`（绕地） | `2k_moon.jpg` | 16 × 8 | 受光，灰色基色 |
| ✨ 背景 | — | — | `2k_stars_milky_way.jpg` | 全屏四边形 | 正交投影，不受光照 |

时间尺度按 **30 秒模拟一年、144 Hz** 设计：

| 运动 | 真实周期 | 每帧增量 | 推导 |
| :--- | :--- | :--- | :--- |
| 地球公转 | 365.25 天 | `0.0833°` | 360° / 30 s ÷ 144 |
| 月球公转 | 27.3 天 | `1.116°` | 30 × 27.3 / 365.25 ≈ 2.24 s，360° / 2.24 s ÷ 144 |
| 地球自转 | 1 天 | `2.0°` | 艺术化处理（严格约 `30.4°`/帧，过快看不清） |

> ℹ️ 所有增量都是「每帧」常量，实际速度受刷新率影响：60 Hz 屏幕上「一年」约需 72 秒。若要严格仿真，应改用 `deltaTime` 推进。

## 🔧 技术要点

变换栈嵌套顺序（`display()` 中）：

```text
世界原点 = 太阳
├── 太阳球体（原点，r = 0.5）
└── glRotatef(earthAngle)  → glTranslatef(5, 0, 0)      地球公转
    ├── 月球轨道线（半径 0.5）
    ├── glRotatef(moonAngle) → glTranslatef(0.5, 0, 0)  → 月球（r = 0.05）
    └── glRotatef(earthSelfAngle)                        → 地球（r = 0.1）
```

- **网格**：`generateSphere(radius, sectors, stacks)` 按经纬参数化生成 `(stacks+1)×(sectors+1)` 个顶点的位置、法线（单位球法线即位置方向）与 UV；`drawTexturedSphere` 每格两个三角形，以立即模式提交。
- **光照**：`GL_LIGHT0` 位于原点（与太阳重合），白色漫反射 + 镜面、环境光 `0.1`、`GL_COLOR_MATERIAL`、`GL_SHININESS = 180`；太阳本身关闭光照绘制。
- **纹理**：SOIL2 加载 JPG，`INVERT_Y | REPEAT` + `GL_LINEAR` 过滤，`GL_MODULATE` 与物体基色混色。
- **背景**：切换正交投影 `gluOrtho2D(-1, 1, -1, 1)`，关闭光照与深度测试后铺满全屏，再恢复矩阵与状态。
- **相机**：极坐标 `camRadius` / `camAngle` 加 `pan*` 平移，`yawAngle` 决定水平视线方向；未实现俯仰。
- **渲染**：双缓冲 + 深度缓冲，`gluPerspective(90°, w/h, 0.1, 100)`，窗口 `2560 × 1600`。

## 📁 项目结构

```text
Earth-Moon_system_simulation_OpenGL/
├── SolarSystemPro.sln              # VS2022 解决方案
└── SolarSystemPro/
    ├── main.cpp                    # 场景、光照、相机、动画、主循环
    ├── texture.h / texture.cpp     # UV 球生成与绘制、SOIL2 纹理加载
    ├── keyboard.h / keyboard.cpp   # 相机状态与键盘回调
    ├── packages.config             # freeglut / GLEW / GLFW 依赖
    ├── SolarSystemPro.vcxproj      # 工程文件（含硬编码第三方库路径）
    └── Assests/                    # 贴图素材
        ├── 2k_earth_daymap.jpg
        ├── 2k_moon.jpg
        ├── 2k_sun.jpg
        └── 2k_stars_milky_way.jpg
```

## 🖼️ 贴图来源与许可

🔗 **贴图来源**：[https://www.solarsystemscope.com/textures/](https://www.solarsystemscope.com/textures/)

| 文件 | 对应天体 |
| :--- | :--- |
| `2k_earth_daymap.jpg` | 地球昼面 |
| `2k_moon.jpg` | 月球 |
| `2k_sun.jpg` | 太阳 |
| `2k_stars_milky_way.jpg` | 银河背景 |

以上素材由 [Solar System Scope](https://www.solarsystemscope.com/textures/) 以 **CC BY 4.0** 许可发布，可自由使用、修改与再分发，但**必须保留署名**。转发或再发布本项目时，请注明素材来源并保留该许可声明。贴图许可仅覆盖图像资源。

## ⚠️ 已知限制

- **硬编码绝对路径**：换机必须修改，且仅 `Debug|x64` 配置完整，`Release` 会链接失败。
- **帧率耦合**：所有角速度均为每帧常量，实际模拟速度随刷新率变化。
- **物理简化**：正圆轨道、无轨道倾角与偏心率、地轴无 23.5° 倾角。
- **资源未释放**：`generateSphere` 中 `new float[]` 分配的数组在程序生命周期内不释放。
- **技术栈偏旧**：固定管线 + 立即模式逐三角形提交，不适合大规模天体。
- 源码为 GBK 编码（非中文代码页终端中文可能乱码）；未设置 VSync。

## ❓ 常见问题

<details>
<summary><b>编译报「无法打开源文件 SOIL2/SOIL2.h」</b></summary>

请在「附加包含目录」中加入 SOIL2 的 `include` 目录。
</details>

<details>
<summary><b>运行后纹理全黑 / 丢失</b></summary>

控制台会打印「加载纹理失败: 路径」。多为工作目录问题：把 `Assests/` 放到 exe 同目录，或在调试属性中把工作目录设为 `$(ProjectDir)`。
</details>

<details>
<summary><b>动画速度不对</b></summary>

速度与刷新率绑定。144 Hz 为设计基准，60 Hz 下约慢 2.4 倍；需要统一速度请改用基于时间的增量。
</details>

## 🗺️ 后续改进

- 用相对路径替换硬编码路径，补齐 `Release` 配置
- 改为基于 `deltaTime` 的时间步进，与刷新率解耦
- 迁移到现代 OpenGL 3.3 Core（VAO/VBO + 着色器）
- 加入地轴倾角、椭圆轨道、鼠标环绕与滚轮缩放
- 补充 `LICENSE`、`CMakeLists.txt` 与跨平台构建

## 📄 许可

- **代码**：仓库暂未声明开源许可证，如需他人自由使用建议补充 MIT。
- **贴图**：[Solar System Scope](https://www.solarsystemscope.com/textures/)，遵循 **CC BY 4.0**，转载须保留署名。
