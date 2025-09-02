#version 410 core

out vec4 FragColor;
in vec3 v_vertexColors;

uniform float u_offset; // uniform variable

void main(){
   FragColor = vec4(v_vertexColors.r - u_offset,
                    v_vertexColors.g,
                    v_vertexColors.b,
                    1.0f);
};