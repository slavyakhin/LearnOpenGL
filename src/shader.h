#ifndef SHADER_H
#define SHADER_H

#include<glad/glad.h>

#include<string>

class Shader
{
public:
    // Shader program ID
    unsigned int ID;

    Shader(const char* vertexPath, const char* fragmentPath);
    void use();
    // set uniform value
    void setBool(const std::string &name, bool value) const;
    void setInt(const std::string &name, int value) const;
    void setFloat(const std::string &name, float value) const;

    void deleteProgram();

    ~Shader();
};


#endif