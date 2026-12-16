#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

struct Msettings
{
    glm::vec3 translateData{0.0f};
    glm::vec3 AngleRotate{0.0f, 1.0f, 0.0f};
    glm::vec3 scale{1.0f};
};

class Model{
    public:
        glm::mat4 ModelMatrix = glm::mat4(1.0f);
        Msettings ModelSetting;
        


        void SetModel(glm::vec3 translateData, glm::vec3 Angles, glm::vec3 scale)
        {
            this->ModelSetting.translateData = translateData;
            this->ModelSetting.AngleRotate = Angles;
            this->ModelSetting.scale = scale;
            this->UpdateModel();
        }

        void SetModel_translate(glm::vec3 translateData)
        {
            this->ModelSetting.translateData = translateData;
        }
        void SetModel_rotate(glm::vec3 Angles)
        {
            this->ModelSetting.AngleRotate = Angles;
        }
        void SetModel_scale(glm::vec3 scale)
        {
            this->ModelSetting.scale = scale;
        }

        void ResetModel()
        {
            this->ModelMatrix = glm::mat4(1.0f);
        }

        void UpdateModel()
        {
            this->ModelMatrix = glm::translate(this->ModelMatrix, this->ModelSetting.translateData);
            glm::mat4 rotation(1.0f);
            rotation = glm::rotate(rotation, glm::radians(this->ModelSetting.AngleRotate[0]), glm::vec3(1,0,0));
            rotation = glm::rotate(rotation, glm::radians(this->ModelSetting.AngleRotate[1]), glm::vec3(0,1,0));
            rotation = glm::rotate(rotation, glm::radians(this->ModelSetting.AngleRotate[2]), glm::vec3(0,0,1));
            this->ModelMatrix *= rotation;
            this->ModelMatrix = glm::scale(this->ModelMatrix, this->ModelSetting.scale);
        }
        

        
};


class Camera{
    public:
        glm::mat4 View{1.0f};
        glm::mat4 Projection{1.0f};

        void SetView()
        {
            this->View = glm::lookAt(
                glm::vec3(0.0f, 0.0f, 5.0f),  // Camera Position
                glm::vec3(0.0f, 0.0f, 0.0f),  // Target
                glm::vec3(0.0f, 1.0f, 0.0f)   // Up
            );
        }

        void SetProjection(int w,int h)
        {
            if (w <= 0 || h <= 0)return;
            
            this->Projection = glm::perspective(
                glm::radians(45.0f),
                (float)w / (float)h,
                0.1f,
                100.0f
            );
        }


        glm::mat4 GetMVP(const Model& model) const
        {
            return this->Projection * this->View * model.ModelMatrix;
        }
};