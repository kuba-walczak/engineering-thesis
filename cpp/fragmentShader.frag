#version 460 core
in float vertex;
out vec4 FragColor;

void main() {
    FragColor = vec4(vertex / 8.0, vertex / 8.0, vertex / 8.0, 1.0);
}
