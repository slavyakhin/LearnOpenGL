#include<gameplay/controllers/fly_camera_controller.h>

#include<glm/glm.hpp>

#include<renderer/camera.h>
#include<input/input_system.h>
#include<input/actions.h>

FlyCameraController::FlyCameraController(
    const input::InputSystem& input_system,
    Camera& camera,
    float camera_speed
) : 
    m_input_system(input_system),
    m_camera(camera),
    m_camera_speed(camera_speed)
{}

void FlyCameraController::update(float dt) {
    // Move
    float forward_input = m_input_system.getAction(actions::MOVE_FORWARD_ID).x;
    float backward_input = m_input_system.getAction(actions::MOVE_BACKWARD_ID).x;
    float left_input = m_input_system.getAction(actions::STRAFE_LEFT_ID).x;
    float right_input = m_input_system.getAction(actions::STRAFE_RIGHT_ID).x;

    glm::vec3 camera_right = m_camera.calculateRight();

    m_camera.translate(forward_input * m_camera.getFront() * dt * m_camera_speed);
    m_camera.translate(backward_input * (-m_camera.getFront()) * dt * m_camera_speed);
    m_camera.translate(left_input * (-camera_right) * dt * m_camera_speed);
    m_camera.translate(right_input * camera_right * dt * m_camera_speed);

    // Zoom
    float zoom_input = m_input_system.getAction(actions::ZOOM_ID).y;

    float fov = m_camera.getFOV();
    fov = glm::clamp(fov - glm::radians(zoom_input), m_min_fov, m_max_fov);
    m_camera.setFOV(fov);

    float cur_sensitivity = m_sensitivity * (glm::tan(fov * 0.5f) / tan(m_base_fov * 0.5f));

    // Look
    float yawInput = m_input_system.getAction(actions::LOOK_ID).x;
    float pitchInput = m_input_system.getAction(actions::LOOK_ID).y;

    m_yaw += yawInput * cur_sensitivity;
    m_pitch = glm::clamp(m_pitch - pitchInput * cur_sensitivity, glm::radians(-89.0f), glm::radians(89.0f));
    m_camera.setFront(calculateFront(m_yaw, m_pitch, m_roll));
}

glm::vec3 FlyCameraController::calculateFront(float yaw, float pitch, float roll) const {
    return glm::normalize(glm::vec3(
        cos(yaw)*cos(pitch),
        sin(pitch),
        sin(yaw)*cos(pitch)
    ));
}
