#include "Camera/FlyCamera.h"

FlyCamera::FlyCamera(const glm::vec3& position, const glm::vec3& Uvector, const glm::vec3& Vvector, const glm::vec3& Nvector)
{
    Cposition = position;

    cameraU = Uvector;
    cameraV = Vvector;
    cameraN = Nvector;
}

FlyCamera::FlyCamera()
{
    Cposition = glm::vec3(0.0f, 0.0f, -10.0f);

    cameraU = glm::vec3(1.0f, 0.0f, 0.0f);
    cameraV = glm::vec3(0.0f, 1.0f, 0.0f);
    cameraN = glm::vec3(0.0f, 0.0f, -1.0f);
}

void FlyCamera::moveInOut(float amount)
{
    Cposition = Cposition + (cameraN * amount);
}

void FlyCamera::moveLeftRight(float amount)
{
    Cposition = Cposition + (cameraU * amount);
}

void FlyCamera::changeYaw(float amount)
{
    float angle = glm::radians(amount);

    glm::mat4 rotationMatrix = glm::rotate(glm::mat4(1.0f), angle, cameraV);

    cameraU = glm::vec3(rotationMatrix * glm::vec4(cameraU, 0.0f));
    cameraN = glm::vec3(rotationMatrix * glm::vec4(cameraN, 0.0f));

    cameraU = glm::normalize(cameraU);
    cameraV = glm::normalize(cameraV);
    cameraN = glm::normalize(cameraN);
}

void FlyCamera::changePitch(float amount)
{
    float angle = glm::radians(amount);

    glm::mat4 rotationMatrix = glm::rotate(glm::mat4(1.0f), angle, cameraU);

    cameraV = glm::vec3(rotationMatrix * glm::vec4(cameraV, 0.0f));
    cameraN = glm::vec3(rotationMatrix * glm::vec4(cameraN, 0.0f));

    cameraU = glm::normalize(cameraU);
    cameraV = glm::normalize(cameraV);
    cameraN = glm::normalize(cameraN);
}

glm::mat4 FlyCamera::getViewMatrix() const
{
    glm::mat4 view = glm::mat4(
        glm::vec4(cameraU.x, cameraV.x, cameraN.x, 0.0f),  // row 0
        glm::vec4(cameraU.y, cameraV.y, cameraN.y, 0.0f),  // row 1
        glm::vec4(cameraU.z, cameraV.z, cameraN.z, 0.0f),  // row 2
        glm::vec4(0, 0, 0, 1)
    );
    view = view * glm::translate(glm::mat4(1.0f), -Cposition);
    return view;
}

