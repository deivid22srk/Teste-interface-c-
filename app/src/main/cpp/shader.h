#pragma once

#include <GLES2/gl2.h>
#include <string>

class Shader {
public:
    Shader();
    ~Shader();
    
    bool loadShader(const std::string& vertexSource, const std::string& fragmentSource);
    void use();
    void destroy();
    
    void setUniform1f(const std::string& name, float value);
    void setUniform2f(const std::string& name, float x, float y);
    void setUniform3f(const std::string& name, float x, float y, float z);
    void setUniform4f(const std::string& name, float x, float y, float z, float w);
    void setUniformMatrix4fv(const std::string& name, const float* matrix);
    
    GLuint getProgram() const { return m_program; }
    
private:
    GLuint compileShader(GLenum type, const std::string& source);
    GLint getUniformLocation(const std::string& name);
    
    GLuint m_program;
    GLuint m_vertexShader;
    GLuint m_fragmentShader;
};