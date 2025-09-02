#version 410 core

out vec4 FragColor;
in vec3 v_vertexColors;

void main(){
   FragColor = vec4(v_vertexColors.r,
                    v_vertexColors.g,
                    v_vertexColors.b,
                    1.0f);
};