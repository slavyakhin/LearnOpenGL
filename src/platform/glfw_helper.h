#ifndef GLFW_HELPER_H
#define GLFW_HELPER_H

#include<algorithm>
#include<GLFW/glfw3.h>

#include<iostream>

/**
 * @note Doesn't work on wayland. Wayland doesn't expose window coordinatex (xpos, ypos)
*/
GLFWmonitor* glfwHelperGetCurrentMonitor(GLFWwindow* w) {
    int winX, winY, winW, winH;
    glfwGetWindowPos(w, &winX, &winY);
    glfwGetWindowSize(w, &winW, &winH);

    int monitorCount = 0;
    GLFWmonitor** monitors = glfwGetMonitors(&monitorCount);

    GLFWmonitor* bestMonitor = nullptr;
    int bestArea = 0;

    for (int i = 0; i < monitorCount; ++i) {
        GLFWmonitor* monitor = monitors[i];
        const GLFWvidmode* mode = glfwGetVideoMode(monitor);
        if (!mode) continue;

        int monitorX, monitorY;
        glfwGetMonitorPos(monitor, &monitorX, &monitorY);
        int monitorW = mode->width;
        int monitorH = mode->height;

        int overlapW = std::max(0, std::min(winX + winW, monitorX + monitorW) - std::max(winX, monitorX));
        int overlapH = std::max(0, std::min(winY + winH, monitorY + monitorH) - std::max(winY, monitorY));
        int area = overlapW * overlapH;

        if (area > bestArea) {
            bestArea = area;
            bestMonitor = monitor;
        }
    }
    return bestMonitor ? bestMonitor : glfwGetPrimaryMonitor();
}

#endif // GLFW_HELPER_H