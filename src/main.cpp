#include "main.h"

#include <iostream>

#include "cmath"
#include "stb_image.h"
#include "utils.h"
// clang-format off
#include "glad/glad.h"
#include "GLFW/glfw3.h"
#include "shader.h"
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
  glfwSwapInterval(1);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cout << "Failed to initialize GLAD" << std::endl;
    return -1;
  }

  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

  // 纹理坐标
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);

  // 纹理过滤
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  int width, height, nrChannels;
  unsigned char* data = stbi_load("container.jpg", &width, &height, &nrChannels, 0);

  unsigned int texture;
  glGenTextures(1, &texture);
  glBindTexture(GL_TEXTURE_2D, texture);
  // 当前bind的纹理对象会被赋值上纹理数据
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
  glGenerateMipmap(GL_TEXTURE_2D);

  stbi_image_free(data);
  // compile shader

  Shader triangleProgram("shader/simple.vert", "shader/simple.frag");

  // clang-format off
  // 给VBO用的顶点数据
  float vertices[] = {
    -0.5,0.5,0.0, 1.0f, 0.0f, 0.0f,0.0,1.0,
    0.5,0.5,0.0, 0.0f, 1.0f, 0.0f, 1.0,1.0, 
    -0.5,-0.5,0.0, 0.0f, 0.0f, 1.0f, 0.0,0.0,
    0.5,-0.5,0.0, 0.0f, 0.5f, 1.0f, 1.0,0.0
  };
  
  //EBO
  unsigned int indices[] = {
    0,1,2,
    2,1,3
  };

  // clang-format on

  // vao会引用vbo而不是绑定，因为vbo的数据是全局的，里面的数据也不只为坐标服务
  unsigned int VBO;
  glGenBuffers(1, &VBO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  unsigned int VAO;
  glGenVertexArrays(1, &VAO);
  glBindVertexArray(VAO);
  // 在glVertexAttribPointer时让vao引用最近bindbuffer的vao
  // stride 写6是因为坐标属性的第一个数值要在vertices里经过6个float值才能到下一个
  // pointer的意思是当前属性在vertices首次被读到要经过多少字节,
  // 第二个写3是因为第一个属性是pos，有三个float值，所以到达color时经过了3个float的偏移，所以是3*sizeof(float)
  // 为shader里的layout变量赋值
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
  glEnableVertexAttribArray(0);
  glEnableVertexAttribArray(1);
  glEnableVertexAttribArray(2);

  unsigned int EBO;
  // EBO和VBO都是Buffer，第一步都是生成Buffer
  glGenBuffers(1, &EBO);
  // ebo会在bind的时候绑定到最近的vao上，所以ebo绑定到了vao上
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

  float offsetX = 0.0;
  float step = 0.1;
  float tick_interval = 0.5;
  float tick_timer = 0.0;
  while (!glfwWindowShouldClose(window)) {
    processInput(window);

    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    // glUseProgram(program);
    triangleProgram.use();
    tick_timer += 0.15;
    if (tick_timer > tick_interval) {
      tick_timer = 0.0;
      offsetX += step;
      if (offsetX >= 0.5) {
        step = -0.1;
        offsetX = 0.5;
      } else if (offsetX <= -0.5) {
        step = 0.1;
        offsetX = -0.5;
      }
      triangleProgram.setFloat("aOffsetX", offsetX);
    }

    // glBindVertexArray(VAO);
    // glDrawArrays(GL_TRIANGLES, 0, 3);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glfwTerminate();
  return 0;
}
