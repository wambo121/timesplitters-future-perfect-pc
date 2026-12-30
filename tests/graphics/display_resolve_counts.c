/* Build the actual display resolve with counted shader creation/destruction. */
#include "rhi.h"

unsigned g_display_shaders_created, g_display_shaders_destroyed;

static RhiShader *counted_shader_create(uint32_t stage, const RhiShaderSource *source,
                                        char *error, size_t error_size)
{
    RhiShader *shader = rhi_shader_create(stage, source, error, error_size);
    if (shader) g_display_shaders_created++;
    return shader;
}

static void counted_shader_destroy(RhiShader *shader)
{
    if (shader) g_display_shaders_destroyed++;
    rhi_shader_destroy(shader);
}

#define rhi_shader_create counted_shader_create
#define rhi_shader_destroy counted_shader_destroy
#include "../../external/ts3FPrecomp/src/d3d/d3d8_display.c"
