#ifndef FLY_CAMERA_CONTROLLER_h
#define FLY_CAMERA_CONTROLLER_h

#include<glm/glm.hpp>

#include<renderer/camera.h>
#include<input/input_system.h>

class FlyCameraController
{
public:
    FlyCameraController(const input::InputSystem& input_system, Camera& camera, float cameraSpeed);
   
    glm::vec3 calculateFront(float yaw, float pitch, float roll) const;
    void update(float dt);
private:
    // Input System
    const input::InputSystem& m_input_system;

    // Renderer: Camera
    Camera& m_camera;

    // Camera state
    float m_camera_speed;
    float m_yaw = glm::radians(-90.0f);
    float m_pitch = 0.0f;
    const float m_roll = 0.0f; // The camera doesn't roll

    // Camera config
    float m_min_fov = glm::radians(1.0f);
    float m_base_fov = glm::radians(90.0f);
    float m_max_fov = glm::radians(150.0f);

    float m_sensitivity = 1E-3f;
};

#endif // FLY_CAMERA_CONTROLLER_h