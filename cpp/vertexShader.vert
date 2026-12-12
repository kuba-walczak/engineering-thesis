#version 460 core
layout (location = 0) in vec3 aPos;

out float vertex;

uniform mat4 transform;

void main() {
    gl_Position = transform * vec4(aPos, 1.0);
    vertex = gl_VertexID;
}
