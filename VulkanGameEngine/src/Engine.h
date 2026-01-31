#pragma once
#include <vector>
#include <optional>
#include <set>
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <cstring>
#include "volk.h"
#include <GLFW/glfw3.h>
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>
#include <windows.h>

// Default window size for the first swapchain
const uint32_t WIDTH = 800;
const uint32_t HEIGHT = 600;

// Indices for queue families we need to render and present
struct QueueFamilyIndices {
    std::optional<uint32_t> graphicsFamily;
    std::optional<uint32_t> presentFamily;
    bool isComplete() { return graphicsFamily.has_value() && presentFamily.has_value(); }
};

// Surface capabilities and modes used to build the swapchain
struct SwapChainSupportDetails {
    VkSurfaceCapabilitiesKHR capabilities;
    std::vector<VkSurfaceFormatKHR> formats;
    std::vector<VkPresentModeKHR> presentModes;
};

class Engine {
public:
    // Public entry points used by main.cpp
    void init();
    bool shouldClose() const;
    void pollEvents();
    void drawFrame();
    void cleanup();

private:
    // Window handle and swapchain resize tracking
    GLFWwindow* window = nullptr;
    bool framebufferResized = false;

    // Core Vulkan instance and device handles
    VkInstance instance = VK_NULL_HANDLE;
    VkDebugUtilsMessengerEXT debug_messenger = VK_NULL_HANDLE;
    VkPhysicalDevice chosenGPU = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    VkSurfaceKHR surface = VK_NULL_HANDLE;

    // Swapchain and image views used for presenting frames
    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    VkFormat swapchainImageFormat = VK_FORMAT_UNDEFINED;
    std::vector<VkImage> swapchainImages;
    std::vector<VkImageView> swapchainImageViews;

    // Queues for submitting draw commands and presenting images
    VkQueue graphicsQueue = VK_NULL_HANDLE;
    VkQueue presentQueue = VK_NULL_HANDLE;
    uint32_t graphicsQueueFamily = 0;

    // Render pass and pipeline for drawing the triangle
    VkExtent2D swapchainExtent{};
    VkRenderPass renderPass = VK_NULL_HANDLE;
    VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;
    VkPipeline graphicsPipeline = VK_NULL_HANDLE;
    std::vector<VkFramebuffer> framebuffers;

    VkBuffer vertexBuffer = VK_NULL_HANDLE;
    VkDeviceMemory vertexBufferMemory = VK_NULL_HANDLE;
    VkBuffer indexBuffer = VK_NULL_HANDLE;
    VkDeviceMemory indexBufferMemory = VK_NULL_HANDLE;

    // Command buffer used to record draw commands
    VkCommandPool commandPool = VK_NULL_HANDLE;
    VkCommandBuffer commandBuffer = VK_NULL_HANDLE;

    // Synchronization objects to coordinate CPU/GPU work
    VkSemaphore renderFinishedSemaphore = VK_NULL_HANDLE;
    VkSemaphore imageAvailableSemaphore = VK_NULL_HANDLE;
    VkFence renderFence = VK_NULL_HANDLE;

    float cameraPositionX = 0.0f;
    float cameraPositionY = 0.0f;
    float cameraZoom = 1.0f;
    double lastFrameTime = 0.0;

    // Game State
    struct Rectangle {
        float x, y, w, h;
        float color[3];
    };
    std::vector<Rectangle> gameObjects;

    // Startup flow
    void initWindow();
    void initVulkan();
    void updateCamera();
    void updateVertexBufferForCamera();
    void cleanupSwapchain();
    void recreateSwapchain();
    void onFramebufferResized();
    static void framebufferResizeCallback(GLFWwindow* window, int width, int height);

    // Core Vulkan setup helpers
    void createRenderPass();
    void pickPhysicalDevice();
    bool isDeviceSuitable(VkPhysicalDevice device);
    bool checkDeviceExtensionSupport(VkPhysicalDevice device);
    QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device);
    SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice device);
    void createLogicalDevice();
    void createSwapchain();
    VkSurfaceFormatKHR chooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availableFormats);
    VkPresentModeKHR chooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes);
    VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities);
    void createImageViews();
    VkShaderModule createShaderModule(const std::vector<uint32_t>& code);
    void createGraphicsPipeline();
    void createFramebuffers();
    void createCommandPool();
    void createCommandBuffer();
    void recordCommandBuffer(VkCommandBuffer commandBuffer, uint32_t imageIndex);
    void createVertexBuffer();
    void createIndexBuffer();
    uint32_t findMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties);
    void createBuffer(VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags properties, VkBuffer& buffer, VkDeviceMemory& bufferMemory);
    void createSyncObjects();
};
