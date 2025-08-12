#include <chrono>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include "../include/glad/glad.h"
#include "../include/GLFW/glfw3.h"

#define numVAOs 1
GLuint renderingProgram;
GLuint vao[numVAOs];


auto startTime = std::chrono::high_resolution_clock::now();
//std::string readShaderSource(const char *filePath) {
//    std::string content;
//    std::ifstream fileStream(filePath, std::ios::in);
//    std::string line = "";
//    while (!fileStream.eof()) {
//        getline(fileStream, line);
//        content.append(line + "\n");
//    }
//    fileStream.close();
//    return content;
//}
std::string readShaderSource(const char *filePath) {
    std::ifstream fileStream(filePath);
    if (!fileStream.is_open()) {
        std::cerr << "Error: Could not open file " << filePath << std::endl;
        return "";
    }

    std::ostringstream contentStream;
    std::string line;

    // 使用 getline() 读取每一行
    while (std::getline(fileStream, line)) {
        contentStream << line << "\n";
    }

    return contentStream.str();
}


double getTime()
{
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - startTime;
    return elapsed.count();
}

GLuint createShaderProgram() {
//    const char *vshaderSource =
//            "#version 460 \n"
//            "void main(void) \n"
//            "{ gl_Position = vec4(0.0, 0.0, 0.0, 1.0); }";
//
//    const char *fshaderSource =
//            "#version 460 \n"
//            "out vec4 color; \n"
//            "void main(void) \n"
//            "{ color = vec4(0.0, 0.0, 1.0, 1.0); }";

    // 与之前相同，同时加入如下代码
    std::string vertShaderStr = readShaderSource("D:\\CL_Project\\learnOpenGL\\src\\vertShader.glsl");
    std::string fragShaderStr = readShaderSource("D:\\CL_Project\\learnOpenGL\\src\\fragShader.glsl");
    const char *vertShaderSrc = vertShaderStr.c_str();
    const char *fragShaderSrc = fragShaderStr.c_str();
    GLuint vShader = glCreateShader(GL_VERTEX_SHADER);
    GLuint fShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(vShader, 1, &vertShaderSrc, NULL);
    glShaderSource(fShader, 1, &fragShaderSrc, NULL);
    glCompileShader(vShader);
    glCompileShader(fShader);
    GLint success;
    glGetShaderiv(vShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(vShader, 512, NULL, infoLog);
        std::cerr << "Vertex shader compilation failed: " << infoLog << std::endl;
    }
    glGetShaderiv(fShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(fShader, 512, NULL, infoLog);
        std::cerr << "Fragment shader compilation failed: " << infoLog << std::endl;
    }

    GLuint vfProgram = glCreateProgram();
    glAttachShader(vfProgram, vShader);
    glAttachShader(vfProgram, fShader);
    glLinkProgram(vfProgram);

    glGetProgramiv(vfProgram, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetProgramInfoLog(vfProgram, 512, NULL, infoLog);
        std::cerr << "Program linking failed: " << infoLog << std::endl;
    }
    return vfProgram;
}

void init(GLFWwindow* window) {
    renderingProgram = createShaderProgram();
    glGenVertexArrays(numVAOs, vao);
    glBindVertexArray(vao[0]);
}

void display(GLFWwindow* window, double  time)
{
    glClear(GL_COLOR_BUFFER_BIT);  // 清除颜色缓冲区
    glUseProgram(renderingProgram);
    glPointSize(30.0f);
    glDrawArrays(GL_POINTS, 0, 1);
}

int main(void)
{
    GLFWwindow* window;

    // 初始化glew库
    if (!glfwInit())
        return -1;

    /* Create a windowed mode window and its OpenGL context */
    window = glfwCreateWindow(640, 480, "Hello World", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    /* Make the window's context current */
    glfwMakeContextCurrent(window);

    // 初始化GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        return -1;
    }
    glfwSwapInterval(1);

    init(window);
    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window))
    {
        display(window, getTime());

        /* Swap front and back buffers */
        glfwSwapBuffers(window);

        /* Poll for and process events */
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

