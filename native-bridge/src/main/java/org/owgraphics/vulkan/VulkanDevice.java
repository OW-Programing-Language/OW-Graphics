package org.owgraphics.vulkan;

import org.lwjgl.PointerBuffer;
import org.lwjgl.system.MemoryStack;
import org.lwjgl.vulkan.*;
import java.nio.IntBuffer;
import static org.lwjgl.vulkan.VK10.*;

/**
 * Standalone Vulkan bootstrap. Does not alter GLFW or the OpenGL provider.
 * Owns one instance, logical device and borrowed graphics queue.
 */
public final class VulkanDevice implements AutoCloseable {
    private final VkInstance instance;
    private final VkPhysicalDevice physicalDevice;
    private final VkDevice device;
    private final VkQueue graphicsQueue;
    private final int graphicsFamily;
    private final String deviceName;
    private final Thread owner = Thread.currentThread();
    private boolean closed;

    private VulkanDevice(VkInstance instance, VkPhysicalDevice physicalDevice,
                         VkDevice device, VkQueue queue, int family, String name) {
        this.instance = instance;
        this.physicalDevice = physicalDevice;
        this.device = device;
        this.graphicsQueue = queue;
        this.graphicsFamily = family;
        this.deviceName = name;
    }

    /** Create a graphics-capable Vulkan 1.0 device, with no presentation surface. */
    public static VulkanDevice open() {
        VkInstance instance = null;
        VkDevice device = null;
        try (MemoryStack stack = MemoryStack.stackPush()) {
            VkApplicationInfo app = VkApplicationInfo.calloc(stack)
                .sType(VK_STRUCTURE_TYPE_APPLICATION_INFO)
                .pApplicationName(stack.UTF8("OW Graphics"))
                .pEngineName(stack.UTF8("OW Graphics"))
                .apiVersion(VK_API_VERSION_1_0);
            VkInstanceCreateInfo info = VkInstanceCreateInfo.calloc(stack)
                .sType(VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO)
                .pApplicationInfo(app);
            PointerBuffer out = stack.mallocPointer(1);
            check(vkCreateInstance(info, null, out), "vkCreateInstance");
            instance = new VkInstance(out.get(0), info);
            IntBuffer count = stack.mallocInt(1);
            check(vkEnumeratePhysicalDevices(instance, count, null), "enumerate device count");
            if (count.get(0) == 0) throw new IllegalStateException("No Vulkan physical devices");
            PointerBuffer devices = stack.mallocPointer(count.get(0));
            check(vkEnumeratePhysicalDevices(instance, count, devices), "enumerate devices");
            VkPhysicalDevice selected = null;
            int family = -1;
            for (int i = 0; i < count.get(0); i++) {
                VkPhysicalDevice candidate = new VkPhysicalDevice(devices.get(i), instance);
                int candidateFamily = findGraphicsFamily(candidate);
                if (candidateFamily >= 0) {
                    selected = candidate;
                    family = candidateFamily;
                    break;
                }
            }
            if (selected == null) throw new IllegalStateException("No Vulkan graphics queue");
            VkPhysicalDeviceProperties properties = VkPhysicalDeviceProperties.calloc(stack);
            vkGetPhysicalDeviceProperties(selected, properties);
            String name = properties.deviceNameString();
            VkDeviceQueueCreateInfo.Buffer queues = VkDeviceQueueCreateInfo.calloc(1, stack);
            queues.get(0).sType(VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO)
                .queueFamilyIndex(family).pQueuePriorities(stack.floats(1.0f));
            VkDeviceCreateInfo deviceInfo = VkDeviceCreateInfo.calloc(stack)
                .sType(VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO).pQueueCreateInfos(queues);
            check(vkCreateDevice(selected, deviceInfo, null, out), "vkCreateDevice");
            device = new VkDevice(out.get(0), selected, deviceInfo);
            vkGetDeviceQueue(device, family, 0, out);
            if (out.get(0) == 0) throw new IllegalStateException("Null Vulkan graphics queue");
            return new VulkanDevice(instance, selected, device,
                new VkQueue(out.get(0), device), family, name);
        } catch (RuntimeException | Error failure) {
            if (device != null) vkDestroyDevice(device, null);
            if (instance != null) vkDestroyInstance(instance, null);
            throw failure;
        }
    }

    private static int findGraphicsFamily(VkPhysicalDevice physical) {
        try (MemoryStack stack = MemoryStack.stackPush()) {
            IntBuffer count = stack.mallocInt(1);
            vkGetPhysicalDeviceQueueFamilyProperties(physical, count, null);
            VkQueueFamilyProperties.Buffer props = VkQueueFamilyProperties.calloc(count.get(0), stack);
            vkGetPhysicalDeviceQueueFamilyProperties(physical, count, props);
            for (int i = 0; i < count.get(0); i++) {
                if (props.get(i).queueCount() > 0 &&
                    (props.get(i).queueFlags() & VK_QUEUE_GRAPHICS_BIT) != 0) return i;
            }
            return -1;
        }
    }

    static void check(int result, String operation) {
        if (result != VK_SUCCESS) {
            throw new IllegalStateException(operation + " failed: VkResult=" + result);
        }
    }

    private void requireOpen() {
        if (Thread.currentThread() != owner) throw new IllegalStateException("Wrong Vulkan owner thread");
        if (closed) throw new IllegalStateException("Vulkan device closed");
    }

    public String deviceName() { requireOpen(); return deviceName; }
    public int graphicsFamily() { requireOpen(); return graphicsFamily; }
    public void waitIdle() { requireOpen(); check(vkDeviceWaitIdle(device), "vkDeviceWaitIdle"); }

    @Override public void close() {
        if (Thread.currentThread() != owner) throw new IllegalStateException("Wrong Vulkan owner thread");
        if (closed) return;
        closed = true;
        try {
            check(vkDeviceWaitIdle(device), "vkDeviceWaitIdle");
        } finally {
            try { vkDestroyDevice(device, null); }
            finally { vkDestroyInstance(instance, null); }
        }
    }
}
