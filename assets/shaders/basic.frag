#version 330 core

  in vec3 vNormal;
  in vec3 vWorldPosition;
  in vec2 vUV;

  uniform vec3 uLightPosition;   // world space; the torch is held at the camera
  uniform sampler2D uTexture;    // the colour of the surface in full light
  uniform vec3 uEmission;        // light the surface gives off itself (the exit); 0 for everything else
  uniform vec3 uFogColor;        // must equal the clear colour, so far walls melt into the background

  out vec4 fragColor;

  const float kAmbient = 0.06;          // light that reaches everything, so nothing is pure black
  const float kTorchStrength = 1.3;         // higher would cut off more of the bright spots at 1.0 (close up, pale mortar already is)
  const float kLinearFalloff = 0.35;
  const float kQuadraticFalloff = 0.15;
  const float kFogDensity = 0.02;       // 99% of the colour is left at 5 squares, 37% at 50, 2% at 100 (the far plane)

  void main()
  {
      vec3 toLight = uLightPosition - vWorldPosition;
      float dist = length(toLight);

      // Lambert: full light when the face looks at the torch, none when it is edge-on.
      // normalize: interpolation can shorten the normal.
      float diffuse = max(dot(normalize(vNormal), toLight / dist), 0.0);

      // The 1.0 keeps it finite close up, where a plain 1 / dist^2 would explode.
      float attenuation = 1.0 / (1.0 + kLinearFalloff * dist + kQuadraticFalloff * dist * dist);

      vec3 surfaceColor = texture(uTexture, vUV).rgb;
      vec3 color = surfaceColor * (kAmbient + kTorchStrength * diffuse * attenuation);

      // Glow is added, not multiplied: it is a light of its own, so it shows even where the
      // torch doesn't reach. Fog still covers it, because the fog is in front of it.
      color += uEmission;

      // Exponential-squared fog: 1 = no fog, 0 = only fog.
      // The torch is at the eye, so dist is also the distance from the viewer.
      float fogDepth = kFogDensity * dist;
      float visibility = exp(-fogDepth * fogDepth);

      fragColor = vec4(mix(uFogColor, color, visibility), 1.0);
  }
