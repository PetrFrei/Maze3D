#version 330 core

  in vec3 vNormal;
  in vec3 vWorldPosition;

  uniform vec3 uLightPosition;   // world space; the torch is held at the camera
  uniform vec3 uBaseColor;       // the colour of this mesh in full light

  out vec4 fragColor;

  const float kAmbient = 0.06;          // light that reaches everything, so nothing is pure black
  const float kTorchStrength = 1.3;         // low enough that the closest wall stays below 1.0
  const float kLinearFalloff = 0.35;
  const float kQuadraticFalloff = 0.15;

  void main()
  {
      vec3 toLight = uLightPosition - vWorldPosition;
      float dist = length(toLight);

      // Lambert: full light when the face looks at the torch, none when it is edge-on.
      // normalize: interpolation can shorten the normal.
      float diffuse = max(dot(normalize(vNormal), toLight / dist), 0.0);

      // The 1.0 keeps it finite close up, where a plain 1 / dist^2 would explode.
      float attenuation = 1.0 / (1.0 + kLinearFalloff * dist + kQuadraticFalloff * dist * dist);

      vec3 color = uBaseColor * (kAmbient + kTorchStrength * diffuse * attenuation);
      fragColor = vec4(color, 1.0);
  }
