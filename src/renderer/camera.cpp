#include<renderer/camera.h>

#include<glm/glm.hpp>
#include<glm/gtc/matrix_transform.hpp>

Camera::Camera(glm::vec3 position,
    glm::vec3 front, glm::vec3 up)
    : 
    m_position(position),
    m_front(front),
    m_up(up)
{}

Camera::Camera(float posX, float posY, float posZ,
    float frontX, float frontY, float frontZ,
    float upX, float upY, float upZ)
    :
    m_position(posX, posY, posZ),
    m_front(frontX, frontY, frontZ),
    m_up(upX, upY, upZ)
{}

glm::vec3 Camera::getPosition() const {
    return m_position;
}
glm::vec3 Camera::getFront() const {
    return m_front; 
}
glm::vec3 Camera::getUp() const {
    return m_up;
}
glm::vec3 Camera::calculateRight() const {
    return glm::normalize(glm::cross(m_front, m_up));
}

void Camera::translate(glm::vec3 v) {
    m_position += v;
}

void Camera::setFront(glm::vec3 front) {
    m_front = front;
}

float Camera::getFOV() const {
    return m_fov;
}

void Camera::setFOV(float fov) {
    m_fov = fov;
}

glm::mat4 Camera::calculateViewMatrix() const {
    return glm::lookAt(m_position, m_position + m_front, m_up);
}

glm::mat4 Camera::calculateProjectionMatrix(float aspect) const {
    return glm::perspective(m_fov, aspect, m_near_plane, m_far_plane);
}
