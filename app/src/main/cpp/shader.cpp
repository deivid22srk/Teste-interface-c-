#include "shader.h"
#include <android/log.h>

#define LOG_TAG "TesteCpp-Shader"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

Shader::Shader() : m_program(0), m_vertexShader(0), m_fragmentShader(0) {
}

Shader::~Shader() {
    destroy();
}

GLuint Shader::compileShader(GLenum type, const std::string& source) {
    GLuint shader = glCreateShader(type);
    if (shader == 0) {
        LOGE("Error creating shader of type %d", type);
        return 0;
    }
    
    const char* sourcePtr = source.c_str();
    glShaderSource(shader, 1, &sourcePtr, nullptr);
    glCompileShader(shader);
    
    GLint compiled;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
    
    if (!compiled) {
        GLint infoLen = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &infoLen);
        
        if (infoLen > 1) {
            char* infoLog = new char[infoLen];
            glGetShaderInfoLog(shader, infoLen, nullptr, infoLog);
            LOGE("Error compiling shader:\n%s", infoLog);
            delete[] infoLog;
        }
        
        glDeleteShader(shader);
        return 0;
    }
    
    return shader;
}

bool Shader::loadShader(const std::string& vertexSource, const std::string& fragmentSource) {
    m_vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
    if (m_vertexShader == 0) {
        return false;
    }
    
    m_fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource);
    if (m_fragmentShader == 0) {
        glDeleteShader(m_vertexShader);
        return false;
    }
    
    m_program = glCreateProgram();
    if (m_program == 0) {
        LOGE("Error creating program");
        return false;
    }
    
    glAttachShader(m_program, m_vertexShader);
    glAttachShader(m_program, m_fragmentShader);
    glLinkProgram(m_program);
    
    GLint linked;
    glGetProgramiv(m_program, GL_LINK_STATUS, &linked);
    
    if (!linked) {
        GLint infoLen = 0;
        glGetProgramiv(m_program, GL_INFO_LOG_LENGTH, &infoLen);
        
        if (infoLen > 1) {
            char* infoLog = new char[infoLen];
            glGetProgramInfoLog(m_program, infoLen, nullptr, infoLog);
            LOGE("Error linking program:\n%s", infoLog);
            delete[] infoLog;
        }
        
        destroy();
        return false;
    }
    
    LOGI("Shader compiled and linked successfully");
    return true;
}

void Shader::use() {
    glUseProgram(m_program);
}

void Shader::destroy() {
    if (m_program != 0) {
        glDeleteProgram(m_program);
        m_program = 0;
    }
    
    if (m_vertexShader != 0) {
        glDeleteShader(m_vertexShader);
        m_vertexShader = 0;
    }
    
    if (m_fragmentShader != 0) {
        glDeleteShader(m_fragmentShader);
        m_fragmentShader = 0;
    }
}

GLint Shader::getUniformLocation(const std::string& name) {
    return glGetUniformLocation(m_program, name.c_str());
}

void Shader::setUniform1f(const std::string& name, float value) {
    GLint location = getUniformLocation(name);
    if (location != -1) {
        glUniform1f(location, value);
    }
}

void Shader::setUniform2f(const std::string& name, float x, float y) {
    GLint location = getUniformLocation(name);
    if (location != -1) {
        glUniform2f(location, x, y);
    }
}

void Shader::setUniform3f(const std::string& name, float x, float y, float z) {
    GLint location = getUniformLocation(name);
    if (location != -1) {
        glUniform3f(location, x, y, z);
    }
}

void Shader::setUniform4f(const std::string& name, float x, float y, float z, float w) {
    GLint location = getUniformLocation(name);
    if (location != -1) {
        glUniform4f(location, x, y, z, w);
    }
}

void Shader::setUniformMatrix4fv(const std::string& name, const float* matrix) {
    GLint location = getUniformLocation(name);
    if (location != -1) {
        glUniformMatrix4fv(location, 1, GL_FALSE, matrix);
    }
}