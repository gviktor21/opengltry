#version 330

in layout(location=0) vec3 position;
in layout(location=1) vec3 vertexColour;
in layout(location=2) mat4 fullTransformMatrix;

out vec3 thecolour;

void main() {
    vec4 original = vec4(position,1);
    vec4 transformed = fullTransformMatrix * original;
    gl_Position = transformed;
    thecolour = vertexColour;
}