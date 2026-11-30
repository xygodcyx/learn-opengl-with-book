#include "main.h"

#include <iostream>

#include "cmath"
#include "utils.h"
// clang-format off
#include "glad/glad.h"
#include "GLFW/glfw3.h"
// clang-format on

void glfw_error_Callback(int code, const char* error) {
  std::cout << "[GLFW Error]: " << error << " \n[GLFW ERROR Code]: " << code << std::endl;
}

void framebuffer_size_callback(GLFWwindow* _, int width, int height) {
  glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
    glfwSetWindowShouldClose(window, true);
  }
}
int main() {
  if (!glfwInit()) {
    return -1;
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
  glfwWindowHintString(GLFW_WAYLAND_APP_ID, "opengl-window");

  glfwSetErrorCallback(glfw_error_Callback);

  GLFWwindow* window = glfwCreateWindow(455, 457, "Hello OpenGl", NULL, NULL);

  if (window == NULL) {
    std::cout << "Failed to Create GLFW Window" << std::endl;
    glfwTerminate();
    return -1;
  }

  glfwMakeContextCurrent(window);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cout << "Failed to initialize GLAD" << std::endl;
    return -1;
  }

  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

  // compile shader
  unsigned int vertex_shader = complie_shader("shader/simple.vert", GL_VERTEX_SHADER);

  unsigned int fragment_shader = complie_shader("shader/simple.frag", GL_FRAGMENT_SHADER);

  unsigned int program = create_program(vertex_shader, fragment_shader);

  // clang-format off
  // 给VBO用的顶点数据
  float vertices[] = {
    -0.5,-0.5,0.0, 1.0f, 0.0f, 0.0f, 
    0.5,-0.5,0.0, 0.0f, 1.0f, 0.0f, 
    0.0,0.5,0.0, 0.0f, 0.0f, 1.0f, 
  };
  
  //EBO
  unsigned int indices[] = {
    0,1,2,
  };

  // clang-format on

  unsigned int VBO;
  glGenBuffers(1, &VBO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  unsigned int VAO;
  glGenVertexArrays(1, &VAO);
  glBindVertexArray(VAO);
  // 让vao引用最近bindbuffer的vao
  // stride 写6是因为坐标属性的第一个数值要在vertices里经过6个float值才能到下一个
  // pointer的意思是当前属性在vertices首次被读到要经过多少字节,
  // 第二个写3是因为第一个属性是pos，有三个float值，所以到达color时经过了3个float的偏移，所以是3*sizeof(float)
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);

  unsigned int EBO;
  glGenBuffers(1, &EBO);
  // ebo会在bind的时候绑定到最近的vao上，所以ebo绑定到了vao上
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

  while (!glfwWindowShouldClose(window)) {
    processInput(window);

    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glUseProgram(program);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    unsigned int uniColor = glGetUniformLocation(program, "uniColor");
    double time = glfwGetTime();
    float greenColor = sin(time) / 2 + 0.5;
    glUniform4f(uniColor, 0.0, greenColor, 0.0, 1.0);

    // glDrawArrays(GL_TRIANGLES, 0, 3);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glfwTerminate();
  return 0;
}
