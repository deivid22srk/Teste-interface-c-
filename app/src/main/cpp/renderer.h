#pragma once

#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#include <vector>
#include <memory>
#include "shader.h"

struct Vertex {
    float x, y, z;
    float r, g, b, a;
};

struct Button {
    float x, y, width, height;
    float r, g, b, a;
    bool pressed;
    int id;
};

class Renderer {
public:
    Renderer();
    ~Renderer();
    
    void init(int width, int height);
    void render();
    void pause();
    void resume();
    void destroy();
    void handleTouch(int action, float x, float y);
    
private:
    void initShaders();
    void createBuffers();
    void renderBackground();
    void renderButtons();
    void renderText();
    
    bool checkTouchOnButton(float x, float y, const Button& button);
    void updateAnimation(float deltaTime);
    
    int m_width;
    int m_height;
    
    std::unique_ptr<Shader> m_shader;
    
    GLuint m_vbo;
    GLuint m_vao;
    
    std::vector<Button> m_buttons;
    std::vector<Vertex> m_vertices;
    
    float m_time;
    float m_lastTime;
    
    // Animation variables
    float m_rotationAngle;
    float m_colorCycle;
    float m_scaleAnimation;
    
    bool m_initialized;
};