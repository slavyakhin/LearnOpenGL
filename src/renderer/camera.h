#ifndef CAMERA_H
#define CAMERA_H

#include<glm/glm.hpp>

class Camera
{
public:
    Camera(glm::vec3 position, glm::vec3 front, glm::vec3 up);
    Camera(float posX, float posY, float posZ,
        float frontX, float frontY, float frontZ,
        float upX, float upY, float upZ);

    ~Camera() noexcept = default;
    
    glm::vec3 getPosition() const;
    glm::vec3 getFront() const;
    glm::vec3 getUp() const;
    glm::vec3 calculateRight() const;
    
    void translate(glm::vec3 v);
    void setFront(glm::vec3 front);

    float getFOV() const;
    void setFOV(float fov);
    
    glm::mat4 calculateViewMatrix() const;
    glm::mat4 calculateProjectionMatrix(float aspect) const;

private:
    glm::vec3 m_position;
    glm::vec3 m_front;
    glm::vec3 m_up;

    float m_fov = glm::radians(45.0f);
    float m_near_plane = 0.1f;
    float m_far_plane = 100.0f;
};

#endif // CAMERA_H