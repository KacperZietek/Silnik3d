#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Shader.h"

class Entity {
protected:
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 rotation = glm::vec3(0.0f);
    glm::vec3 scale = glm::vec3(1.0f);

public:
    void setPosition(glm::vec3 pos) { position = pos; }
    void setRotation(glm::vec3 rot) { rotation = rot; }
    void setScale(glm::vec3 s) { scale = s; }

    
    glm::mat4 getModelMatrix() const {
        glm::mat4 model = glm::mat4(1.0f); 
        model = glm::translate(model, position); 
        model = glm::rotate(model, glm::radians(rotation.x), glm::vec3(1, 0, 0)); 
        model = glm::rotate(model, glm::radians(rotation.y), glm::vec3(0, 1, 0)); 
        model = glm::rotate(model, glm::radians(rotation.z), glm::vec3(0, 0, 1)); 
        model = glm::scale(model, scale); 
        return model;
    }

    virtual void draw(Shader& shader) = 0;
};
