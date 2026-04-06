#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>
class FlyCamera
{
public:
    FlyCamera(const glm::vec3& position, const glm::vec3& Uvector, const glm::vec3& Vvector, const glm::vec3& Nvector);
    FlyCamera();
    void moveInOut(float amount);
    void moveLeftRight(float amount);


    void changeYaw(float amount);
    void changePitch(float amount);

    glm::mat4 getViewMatrix() const;

private:
    glm::vec3 Cposition;
    //Orientations
    glm::vec3 cameraU;
    glm::vec3 cameraV;
    glm::vec3 cameraN;

};