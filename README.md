# SuperRHI – Rendering Hardware Interface (Vulkan Backend)

SuperRHI is a lightweight Rendering Hardware Interface (RHI) that exposes a simple, GLFW-style API
(RHI_Init, RHI_DrawFrame, etc.) and hides all Vulkan boilerplate behind clean 
C++ classes.

It is designed both as:
- a **teaching project** (instance / device / swapchain / pipeline lifetimes),
- and a **reusable rendering module** for your own projects.



============================================================
1. **What You Get :)**
============================================================

SuperRHI automatically handles:

• **Window / surface creation** (GLFW + Vulkan surface)  
• **Vulkan instance** (validation layers + debug messenger)  
• **Physical / logical device selection**  
• **Swapchain creation + image views**  
• **Render pass + framebuffers**  
• **Graphics pipeline** (SPIR-V shaders, vertex input, rasterization, blending…)  
• **Vertex buffer** (positions + colors)  
• **Uniform buffer** (MVP)  
• **Descriptor set layout + pool + sets**  
• **Command pool + command buffers**   
• **Rendering loop** (RHI_DrawFrame)

From the user's perspective: **you never touch Vulkan directly.**

============================================================
2. **Lifetime Model – Create / Cleanup / Destroy**
============================================================

Every Vulkan object wrapper (VulkanInstance, VulkanSwapchain, VulkanPipeline, etc.) follows the same logic:

**Create()**  
    Allocates and initializes Vulkan resources  
    (vkCreateInstance, vkCreateSwapchainKHR, vkCreateRenderPass, vkCreateBuffer, etc.)

**Cleanup()**  
    Destroys Vulkan GPU resources  
    (vkDestroyBuffer, vkDestroySwapchainKHR, vkDestroyRenderPass...)  
    Does *NOT* delete the C++ wrapper object.

**DestroyXXX()** (via RHI)  
    Calls Cleanup(), deletes the wrapper (delete), and sets pointer = nullptr.

From the user point of view:

• You NEVER call Cleanup()  
• You call **RHI_DestroyXXX()** (cleanup + delete)  
• Or simply **RHI_Shutdown()** (destroy everything + window + glfwTerminate)

Summary:
    Cleanup      = destroy GPU Vulkan objects  
    DestroyXXX   = Cleanup + destroy wrapper  
    RHI_Shutdown = destroy all + close window



============================================================
3. **Integrating SuperRHI in Your Project**
============================================================

--------------------------
3.1. **Files to include**
--------------------------

**Core RHI:**
    RHI.h / RHI.cpp
    APIRenderer.h / APIRenderer.cpp

**Interface layer:**
    IInstance.h
    ISurface.h
    IDevice.h
    ISwapchain.h
    IRenderPass.h
    IFramebuffer.h
    IPipeline.h
    IBuffer.h
    ICommandPool.h
    ICommandBuffer.h
       ect ......

**Vulkan backend:**
    VulkanInstance.h / .cpp
    VulkanSurface.h / .cpp
    VulkanDevice.h / .cpp
    VulkanSwapchain.h / .cpp
    VulkanRenderPass.h / .cpp
    VulkanFramebuffer.h / .cpp
    VulkanPipeline.h / .cpp
    VulkanBuffer.h / .cpp
    VulkanCommandPool.h / .cpp
    VulkanCommandBuffer.h / .cpp ect

**Utility:**
    MVP.h
    Vertex2DColor.h
    PipelineConfig.h

--------------------------
3.2. **External Dependencies**
--------------------------

Required libraries:

• **Vulkan SDK**
    Include: $(VULKAN_SDK)\Include  
    Lib:     $(VULKAN_SDK)\Lib  
    Library: vulkan-1.lib

• **GLFW (Vulkan-enabled)**  
    Library: glfw3.lib

• **Volk** (function loading)

• **GLM** (math: mat4, perspective…)

Visual Studio setup:

- Add include dirs: Vulkan, GLFW, Volk, GLM  
- Add lib dirs: Vulkan, GLFW  
- Add to “Additional Dependencies”:
        vulkan-1.lib  
        glfw3.lib  



--------------------------
3.3. **Shaders**
--------------------------

SuperRHI expects **SPIR-V shaders**:

    shaders/vert.spv
    shaders/frag.spv

• Must exist next to your executable  
• Compile with glslc  
• Must match the pipeline’s vertex layout (e.g. Vertex2DColor)



============================================================
4. **RHI Public API – Example main()**
============================================================

--------------------------
4.1. **Initialization**
--------------------------

    #include "RHI.h"

    int main()
    {
        // 1. Init RHI + create window
        RHI_Init(RenderAPI::VULKAN, 800, 600, "SuperRHI Demo");

        // 2. Core Vulkan objects
        RHI_CreateInstance();
        RHI_CreateSurface();
        RHI_CreateDevice();
        RHI_CreateSwapchain();
        RHI_CreateRenderPass();
        RHI_CreateFramebuffers();

        // 3. Pipeline configuration
        PipelineConfig cfg;
        cfg.polygonMode    = PolygonMode::Fill;
        cfg.cullMode       = CullMode::Back;
        cfg.frontFace      = FrontFace::Clockwise;
        cfg.enableBlending = false;

        RHI_CreatePipeline(cfg);

        // 4. Buffers
        RHI_CreateUniformBuffer();

        Vertex2DColor cubeVertices[] = { /* your geometry */ };
        uint32_t count = sizeof(cubeVertices) / sizeof(cubeVertices[0]);
        RHI_CreateVertexBuffer(cubeVertices, count);

        // 5. Commands
        RHI_CreateCommandPool();
        RHI_CreateCommandBuffers();



--------------------------
4.2. **Main Loop**
--------------------------

        while (!RHI_ShouldClose()) {
            RHI_PollEvents();
            RHI_DrawFrame();
        }



--------------------------
4.3. **Shutdown**
--------------------------

        RHI_Shutdown();
        return 0;
    }



============================================================
5. INTERNAL MAPPING – RHI → VULKAN (VISUAL SUMMARY)
============================================================

------------------------------------------------------------
RHI FUNCTION                →        MAIN VULKAN ACTIONS
------------------------------------------------------------

RHI_CreateInstance()        →   vkCreateInstance()
                                 + validation layers
                                 + debug messenger

RHI_CreateSurface()         →   glfwCreateWindowSurface()

RHI_CreateDevice()          →   Physical device selection
                                 Find queue families
                                 vkCreateDevice()
                                 vkGetDeviceQueue()

RHI_CreateSwapchain()       →   Choose format / present mode / extent
                                 vkCreateSwapchainKHR()
                                 vkGetSwapchainImagesKHR()
                                 vkCreateImageView()
                                 Create semaphores + fences (per-frame)

RHI_CreateRenderPass()      →   vkCreateRenderPass()
                                 (color/depth attachments)

RHI_CreateFramebuffers()    →   vkCreateFramebuffer() per swapchain image

RHI_CreatePipeline()        →   Load SPIR-V (vert.spv, frag.spv)
                                 vkCreateShaderModule()
                                 Configure vertex input
                                 Create descriptor set layout
                                 Create pipeline layout
                                 vkCreateGraphicsPipelines()

RHI_CreateVertexBuffer()    →   vkCreateBuffer()
                                 vkAllocateMemory()
                                 vkBindBufferMemory()
                                 Map memory + memcpy()

RHI_CreateUniformBuffer()   →   Same steps as vertex buffer
                                 (but CPU-updated each frame)

RHI_CreateCommandPool()     →   vkCreateCommandPool()

RHI_CreateCommandBuffers()  →   vkAllocateCommandBuffers()
                                 Store one per swapchain image

------------------------------------------------------------
RHI_DrawFrame()  (FULL PIPELINE)
------------------------------------------------------------

1.  Wait for fence
2.  vkAcquireNextImageKHR()
3.  vkBeginCommandBuffer()
4.  vkCmdBeginRenderPass()
5.  vkCmdBindPipeline()
6.  vkCmdBindVertexBuffers()
7.  vkCmdBindDescriptorSets()
8.  vkCmdDraw()
9.  vkCmdEndRenderPass()
10. vkEndCommandBuffer()
11. vkQueueSubmit()     (with semaphores)
12. vkQueuePresentKHR()

============================================================
6. **Cleanup vs Destroy – Summary**
============================================================

**Cleanup():**  
    Frees Vulkan GPU handles.  
    Does NOT delete wrapper.

**DestroyXXX():**  
    Calls Cleanup()  
    Deletes the wrapper  
    Sets pointer = nullptr

**RHI_Shutdown():**  
    Calls all DestroyXXX() in reverse-safe order  
    Destroys GLFW window  
    Calls glfwTerminate()



============================================================
7. **Minimal Integration Checklist**
============================================================

To integrate SuperRHI:

1) Copy all RHI.*, APIRenderer.*, I*.h, Vulkan*.h/.cpp, MVP.h, Vertex*.h  
2) Link Vulkan SDK + GLFW + Volk + GLM  
3) Provide SPIR-V shaders (shaders/vert.spv, shaders/frag.spv)  
4) Provide vertex geometry matching pipeline layout  
5) In main():  
       RHI_Init → RHI_CreateInstance … → RHI_CreateCommandBuffers  
       Loop: RHI_DrawFrame  
       RHI_Shutdown  
6) Respect creation/destruction order.

If these steps are correct, SuperRHI runs in any project.

