[x]First windowaaq

[x]Hello Triangle [你好，三角形](https://learnopengl-cn.github.io/01%20Getting%20started/04%20Hello%20Triangle/)
indices 的类型一定是unsigned int，不能误写为float，这些是一一对应的，与下文中的*glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);*

VAO VBO EBO/IBO

ebo绑定到最近的vao（glGenVertexArrays）上，vbo（GL_ELEMENT_ARRAY_BUFFER）是全局的数据，只是数据而已，它有什么用取决于vao和具体的program里的shader，而vao会在glVertexAttribPointer的时候引用最近的vbo（GL_ARRAY_BUFFER）

用EBO的时候，虽然顶点可以复用，但每个顶点还是要描述完全，OpenGL不会自动闭合的
[x]Shader

vert可以和frag互通，比如vert里的out var可以跟frag里的in var互通

[x]Shader Class

创建一个shader的过程：

glCreateShader、glShaderSource、glCompileShader

创建一个program的过程：
glCreateProgram、glAttackShader、glLinkProgram、glDeleteProgram

设置对应shader的时候，一定要先use这个shader的program
[x]Shader Uniform

glGetUniformLocation

glUniform4f

[x]Vertex Shader

gl_Position的x和y其实就是坐标系里的x和y，没有什么复杂的

[x]Texture
glTexParameteri 先要设置

纹理坐标
GL_TEXTURE_WRAP_S
GL_TEXTURE_WRAP_T

纹理过滤
GL_TEXTURE_MIN_FILTER
GL_TEXTURE_MAG_FILTER

还要获取图片的像素数据，用stb_image库来获取

接着就是GenTexture、BindTexture、以及赋值TexImage2D和GenerateMipmap

