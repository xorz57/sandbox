#version 460 core

struct PointLight {
  vec3 position;
  float range;
  vec3 color;
  float intensity;
};

struct DirectionalLight {
  vec3 direction;
  vec3 color;
  float intensity;
};

#define MAX_POINT_LIGHTS 2
#define MAX_DIRECTIONAL_LIGHTS 2

uniform vec3 u_camera_position;

uniform sampler2D u_diffuse_texture;

uniform vec3 u_ambient_light;

uniform int u_point_light_count;
uniform PointLight u_point_lights[MAX_POINT_LIGHTS];

uniform int u_directional_light_count;
uniform DirectionalLight u_directional_lights[MAX_DIRECTIONAL_LIGHTS];

in vec3 v_world_position;
in vec3 v_world_normal;
in vec2 v_uv;

out vec4 f_color;

vec3 calculate_directional_light(DirectionalLight light, vec3 normal, vec3 view_direction, vec3 diffuse_color) {
  const vec3 light_direction = normalize(-light.direction);
  const vec3 halfway_direction = normalize(light_direction + view_direction);

  const float diffuse_factor = max(dot(normal, light_direction), 0.0);
  const float specular_factor = (diffuse_factor > 0.0) ? pow(max(dot(normal, halfway_direction), 0.0), 32.0) : 0.0;

  const vec3 radiance = light.color * light.intensity;

  const vec3 diffuse = radiance * diffuse_factor * diffuse_color;
  const vec3 specular = radiance * specular_factor;

  return diffuse + specular;
}

vec3 calculate_point_light(PointLight light, vec3 normal, vec3 world_position, vec3 view_direction, vec3 diffuse_color) {
  const vec3 light_direction = normalize(light.position - world_position);
  const vec3 halfway_direction = normalize(light_direction + view_direction);

  const float d = distance(light.position, world_position);
  const float d2 = d * d;

  float w2 = 1.0;
  if (light.range > 0.0) {
    const float r = clamp(d / light.range, 0.0, 1.0);
    const float r4 = r * r * r * r;
    const float w = 1.0 - r4;
    w2 = w * w;
  }

  const float attenuation = w2 / max(d2, 1.0);

  const float diffuse_factor = max(dot(normal, light_direction), 0.0);
  const float specular_factor = (diffuse_factor > 0.0) ? pow(max(dot(normal, halfway_direction), 0.0), 32.0) : 0.0;

  const vec3 radiance = light.color * light.intensity * attenuation;

  const vec3 diffuse = radiance * diffuse_factor * diffuse_color;
  const vec3 specular = radiance * specular_factor;

  return diffuse + specular;
}

void main() {
  const vec3 world_normal = normalize(v_world_normal);

  const vec3 view_direction = normalize(u_camera_position - v_world_position);

  const vec3 diffuse_color = texture(u_diffuse_texture, v_uv).rgb;

  vec3 color = u_ambient_light * diffuse_color;

  for(int i = 0; i < u_directional_light_count; i++) {
    color += calculate_directional_light(u_directional_lights[i], world_normal, view_direction, diffuse_color);
  }
  for(int i = 0; i < u_point_light_count; i++) {
    color += calculate_point_light(u_point_lights[i], world_normal, v_world_position, view_direction, diffuse_color);
  }

  f_color = vec4(color, 1.0);
}
