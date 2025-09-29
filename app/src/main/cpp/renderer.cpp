#include "renderer.h"
#include <android/log.h>
#include <cmath>
#include <chrono>

#define LOG_TAG "TesteCpp-Renderer"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// Vertex shader source
static const char* vertexShaderSource = R"(
attribute vec3 a_position;
attribute vec4 a_color;
uniform mat4 u_mvpMatrix;
uniform float u_time;
uniform vec2 u_resolution;
varying vec4 v_color;
varying vec2 v_position;

void main() {
    vec3 pos = a_position;
    
    // Add some vertex animation based on time
    float wave = sin(u_time * 2.0 + pos.x * 10.0) * 0.02;
    pos.y += wave;
    
    gl_Position = u_mvpMatrix * vec4(pos, 1.0);
    v_color = a_color;
    v_position = pos.xy;
}
)";

// Fragment shader source
static const char* fragmentShaderSource = R"(
precision mediump float;
uniform float u_time;
uniform vec2 u_resolution;
varying vec4 v_color;
varying vec2 v_position;

void main() {
    vec2 uv = v_position;
    
    // Create animated gradient effect
    float gradient = sin(u_time + uv.x * 5.0) * 0.3 + 0.7;
    float pulse = sin(u_time * 3.0) * 0.1 + 0.9;
    
    vec4 color = v_color;
    color.rgb *= gradient * pulse;
    
    // Add glow effect
    float dist = length(uv);
    float glow = exp(-dist * 2.0) * 0.3;
    color.rgb += glow;
    
    gl_FragColor = color;
}
)";

Renderer::Renderer() 
    : m_width(0), m_height(0), m_vbo(0), m_vao(0), m_time(0.0f), m_lastTime(0.0f),
      m_rotationAngle(0.0f), m_colorCycle(0.0f), m_scaleAnimation(1.0f), m_initialized(false) {
}

Renderer::~Renderer() {
    destroy();
}

void Renderer::init(int width, int height) {
    LOGI("Renderer init: %d x %d", width, height);
    
    m_width = width;
    m_height = height;
    
    // Enable blending for transparency
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    // Set viewport
    glViewport(0, 0, width, height);
    
    initShaders();
    createBuffers();
    
    // Create interactive buttons
    m_buttons.clear();
    
    // Convert screen coordinates to normalized coordinates
    float buttonWidth = 0.3f;
    float buttonHeight = 0.15f;
    
    // Button 1 - Red
    Button btn1;
    btn1.x = -0.6f; btn1.y = 0.3f;
    btn1.width = buttonWidth; btn1.height = buttonHeight;
    btn1.r = 1.0f; btn1.g = 0.2f; btn1.b = 0.2f; btn1.a = 0.8f;
    btn1.pressed = false;
    btn1.id = 1;
    m_buttons.push_back(btn1);
    
    // Button 2 - Green
    Button btn2;
    btn2.x = 0.0f; btn2.y = 0.3f;
    btn2.width = buttonWidth; btn2.height = buttonHeight;
    btn2.r = 0.2f; btn2.g = 1.0f; btn2.b = 0.2f; btn2.a = 0.8f;
    btn2.pressed = false;
    btn2.id = 2;
    m_buttons.push_back(btn2);
    
    // Button 3 - Blue
    Button btn3;
    btn3.x = 0.6f; btn3.y = 0.3f;
    btn3.width = buttonWidth; btn3.height = buttonHeight;
    btn3.r = 0.2f; btn3.g = 0.2f; btn3.b = 1.0f; btn3.a = 0.8f;
    btn3.pressed = false;
    btn3.id = 3;
    m_buttons.push_back(btn3);
    
    // Button 4 - Purple (bottom)
    Button btn4;
    btn4.x = -0.3f; btn4.y = -0.3f;
    btn4.width = buttonWidth; btn4.height = buttonHeight;
    btn4.r = 1.0f; btn4.g = 0.2f; btn4.b = 1.0f; btn4.a = 0.8f;
    btn4.pressed = false;
    btn4.id = 4;
    m_buttons.push_back(btn4);
    
    // Button 5 - Orange (bottom)
    Button btn5;
    btn5.x = 0.3f; btn5.y = -0.3f;
    btn5.width = buttonWidth; btn5.height = buttonHeight;
    btn5.r = 1.0f; btn5.g = 0.6f; btn5.b = 0.2f; btn5.a = 0.8f;
    btn5.pressed = false;
    btn5.id = 5;
    m_buttons.push_back(btn5);
    
    m_initialized = true;
    
    // Get initial time
    auto now = std::chrono::steady_clock::now();
    auto duration = now.time_since_epoch();
    m_lastTime = std::chrono::duration<float>(duration).count();
    
    LOGI("Renderer initialized successfully with %d buttons", (int)m_buttons.size());
}

void Renderer::initShaders() {
    m_shader = std::make_unique<Shader>();
    
    if (!m_shader->loadShader(vertexShaderSource, fragmentShaderSource)) {
        LOGE("Failed to load shaders");
        return;
    }
    
    LOGI("Shaders loaded successfully");
}

void Renderer::createBuffers() {
    // Generate VBO
    glGenBuffers(1, &m_vbo);
    
    LOGI("Buffers created: VBO=%d", m_vbo);
}

void Renderer::render() {
    if (!m_initialized || !m_shader) {
        return;
    }
    
    // Update time
    auto now = std::chrono::steady_clock::now();
    auto duration = now.time_since_epoch();
    float currentTime = std::chrono::duration<float>(duration).count();
    float deltaTime = currentTime - m_lastTime;
    m_time = currentTime;
    m_lastTime = currentTime;
    
    updateAnimation(deltaTime);
    
    // Clear screen with animated background color
    float bgR = 0.1f + sin(m_colorCycle * 0.5f) * 0.1f;
    float bgG = 0.1f + sin(m_colorCycle * 0.7f) * 0.1f;
    float bgB = 0.2f + sin(m_colorCycle * 0.3f) * 0.1f;
    glClearColor(bgR, bgG, bgB, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    
    renderBackground();
    renderButtons();
}

void Renderer::renderBackground() {
    m_shader->use();
    
    // Create identity matrix (simplified)
    float mvpMatrix[16] = {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };
    
    m_shader->setUniformMatrix4fv("u_mvpMatrix", mvpMatrix);
    m_shader->setUniform1f("u_time", m_time);
    m_shader->setUniform2f("u_resolution", (float)m_width, (float)m_height);
    
    // Create animated background triangles
    std::vector<Vertex> bgVertices;
    
    // Animated triangles in background
    for (int i = 0; i < 12; i++) {
        float angle = (float)i / 12.0f * 2.0f * 3.14159f + m_rotationAngle * 0.2f;
        float radius = 0.8f + sin(m_time + i * 0.5f) * 0.1f;
        
        float x = cos(angle) * radius;
        float y = sin(angle) * radius;
        
        float colorPhase = (float)i / 12.0f + m_colorCycle * 0.1f;
        float r = sin(colorPhase * 2.0f * 3.14159f) * 0.3f + 0.4f;
        float g = sin((colorPhase + 0.33f) * 2.0f * 3.14159f) * 0.3f + 0.4f;
        float b = sin((colorPhase + 0.66f) * 2.0f * 3.14159f) * 0.3f + 0.4f;
        
        // Triangle vertices
        bgVertices.push_back({0.0f, 0.0f, 0.0f, r, g, b, 0.3f});
        bgVertices.push_back({x, y, 0.0f, r, g, b, 0.1f});
        
        float nextAngle = (float)(i + 1) / 12.0f * 2.0f * 3.14159f + m_rotationAngle * 0.2f;
        float nextX = cos(nextAngle) * radius;
        float nextY = sin(nextAngle) * radius;
        bgVertices.push_back({nextX, nextY, 0.0f, r, g, b, 0.1f});
    }
    
    // Upload and render background
    if (!bgVertices.empty()) {
        glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
        glBufferData(GL_ARRAY_BUFFER, bgVertices.size() * sizeof(Vertex), bgVertices.data(), GL_DYNAMIC_DRAW);
        
        GLint posAttrib = glGetAttribLocation(m_shader->getProgram(), "a_position");
        GLint colorAttrib = glGetAttribLocation(m_shader->getProgram(), "a_color");
        
        if (posAttrib != -1) {
            glEnableVertexAttribArray(posAttrib);
            glVertexAttribPointer(posAttrib, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
        }
        
        if (colorAttrib != -1) {
            glEnableVertexAttribArray(colorAttrib);
            glVertexAttribPointer(colorAttrib, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(3 * sizeof(float)));
        }
        
        glDrawArrays(GL_TRIANGLES, 0, bgVertices.size());
    }
}

void Renderer::renderButtons() {
    if (m_buttons.empty()) return;
    
    std::vector<Vertex> buttonVertices;
    
    for (const auto& button : m_buttons) {
        float scale = button.pressed ? 0.9f * m_scaleAnimation : 1.0f * m_scaleAnimation;
        float alpha = button.pressed ? 1.0f : button.a;
        
        float left = button.x - button.width * 0.5f * scale;
        float right = button.x + button.width * 0.5f * scale;
        float top = button.y + button.height * 0.5f * scale;
        float bottom = button.y - button.height * 0.5f * scale;
        
        // Add pulsing effect to pressed buttons
        float pulse = button.pressed ? sin(m_time * 10.0f) * 0.2f + 0.8f : 1.0f;
        float r = button.r * pulse;
        float g = button.g * pulse;
        float b = button.b * pulse;
        
        // Create button quad (2 triangles)
        // Triangle 1
        buttonVertices.push_back({left, bottom, 0.0f, r, g, b, alpha});
        buttonVertices.push_back({right, bottom, 0.0f, r, g, b, alpha});
        buttonVertices.push_back({left, top, 0.0f, r, g, b, alpha});
        
        // Triangle 2
        buttonVertices.push_back({right, bottom, 0.0f, r, g, b, alpha});
        buttonVertices.push_back({right, top, 0.0f, r, g, b, alpha});
        buttonVertices.push_back({left, top, 0.0f, r, g, b, alpha});
    }
    
    if (!buttonVertices.empty()) {
        glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
        glBufferData(GL_ARRAY_BUFFER, buttonVertices.size() * sizeof(Vertex), buttonVertices.data(), GL_DYNAMIC_DRAW);
        
        GLint posAttrib = glGetAttribLocation(m_shader->getProgram(), "a_position");
        GLint colorAttrib = glGetAttribLocation(m_shader->getProgram(), "a_color");
        
        if (posAttrib != -1) {
            glEnableVertexAttribArray(posAttrib);
            glVertexAttribPointer(posAttrib, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
        }
        
        if (colorAttrib != -1) {
            glEnableVertexAttribArray(colorAttrib);
            glVertexAttribPointer(colorAttrib, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(3 * sizeof(float)));
        }
        
        glDrawArrays(GL_TRIANGLES, 0, buttonVertices.size());
    }
}

void Renderer::updateAnimation(float deltaTime) {
    m_rotationAngle += deltaTime;
    m_colorCycle += deltaTime;
    
    // Pulsing scale animation
    m_scaleAnimation = 1.0f + sin(m_time * 2.0f) * 0.05f;
    
    // Reset pressed state after a short time
    for (auto& button : m_buttons) {
        if (button.pressed) {
            // Keep pressed state for visual feedback
        }
    }
}

bool Renderer::checkTouchOnButton(float x, float y, const Button& button) {
    // Convert screen coordinates to normalized coordinates
    float normX = (x / (float)m_width) * 2.0f - 1.0f;
    float normY = 1.0f - (y / (float)m_height) * 2.0f;
    
    float left = button.x - button.width * 0.5f;
    float right = button.x + button.width * 0.5f;
    float top = button.y + button.height * 0.5f;
    float bottom = button.y - button.height * 0.5f;
    
    return (normX >= left && normX <= right && normY >= bottom && normY <= top);
}

void Renderer::handleTouch(int action, float x, float y) {
    LOGI("Touch event: action=%d, pos=(%f, %f)", action, x, y);
    
    for (auto& button : m_buttons) {
        if (checkTouchOnButton(x, y, button)) {
            if (action == 0) { // ACTION_DOWN
                button.pressed = true;
                LOGI("Button %d pressed!", button.id);
            } else if (action == 1) { // ACTION_UP
                button.pressed = false;
                LOGI("Button %d released!", button.id);
            }
            break;
        }
    }
}

void Renderer::pause() {
    LOGI("Renderer paused");
}

void Renderer::resume() {
    LOGI("Renderer resumed");
    
    // Reset time to avoid large time jumps
    auto now = std::chrono::steady_clock::now();
    auto duration = now.time_since_epoch();
    m_lastTime = std::chrono::duration<float>(duration).count();
}

void Renderer::destroy() {
    LOGI("Renderer destroy");
    
    if (m_vbo != 0) {
        glDeleteBuffers(1, &m_vbo);
        m_vbo = 0;
    }
    
    if (m_vao != 0) {
        glDeleteVertexArrays(1, &m_vao);
        m_vao = 0;
    }
    
    if (m_shader) {
        m_shader->destroy();
        m_shader.reset();
    }
    
    m_buttons.clear();
    m_vertices.clear();
    
    m_initialized = false;
}