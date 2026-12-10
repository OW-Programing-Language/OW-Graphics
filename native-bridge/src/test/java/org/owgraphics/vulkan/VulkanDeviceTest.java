package org.owgraphics.vulkan;

import org.junit.Test;
import org.junit.Assume;
import static org.junit.Assert.*;
import static org.lwjgl.vulkan.VK10.*;

public final class VulkanDeviceTest {
    @Test public void resultCheckingRejectsErrors() {
        VulkanDevice.check(VK_SUCCESS, "success");
        try {
            VulkanDevice.check(VK_ERROR_INITIALIZATION_FAILED, "test");
            fail("Expected Vulkan error");
        } catch (IllegalStateException expected) {
            assertTrue(expected.getMessage().contains("VkResult="));
        }
    }

    @Test public void realDeviceLifecycle() {
        Assume.assumeTrue("Enable with -Dow.vulkan.smoke=true",
            Boolean.getBoolean("ow.vulkan.smoke"));
        for (int i = 0; i < 2; i++) {
            VulkanDevice device = VulkanDevice.open();
            try (VulkanDevice owned = device) {
                assertFalse(owned.deviceName().isBlank());
                assertTrue(owned.graphicsFamily() >= 0);
                owned.waitIdle();
                System.out.println("Vulkan device: " + owned.deviceName());
            }
            device.close();
            try {
                device.deviceName();
                fail("Closed device must reject access");
            } catch (IllegalStateException expected) {
                assertTrue(expected.getMessage().contains("closed"));
            }
        }
    }
}
