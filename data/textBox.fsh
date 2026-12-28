uniform sampler2D texture1;
uniform vec4 color;
out vec4 PixelColor;
in vec2 v_uv1;


void main()
{
    float glyphCoverage = texture(texture1, v_uv1).r;
    PixelColor = vec4(color.rgb, glyphCoverage * color.a);
}

