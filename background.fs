#version 330

uniform float seconds;
uniform vec2 resolution;
out vec4 finalColor;

float random(float x) {
    return fract(sin(x) * 43758.5453);
}

void main() {
    vec2 uv = (gl_FragCoord.xy * 2.0 - resolution.xy) / min(resolution.y, resolution.x);
    vec2 uv0 = uv;
    
    vec3 colorAccumulator = vec3(0.0); // Aici strângem lumina
    
    float patternType = floor(seconds / 4.0);
    float transition = fract(seconds / 4.0);

    for (float i = 0.0; i < 3.0; i++) {
        uv = fract(uv * 1.5) - 0.5;
        
        float d;
        if (mod(patternType, 3.0) < 1.0) {
            d = length(uv) * exp(-length(uv0));
        } else if (mod(patternType, 3.0) < 2.0) {
            d = abs(uv.x * uv.y) * 2.0;
        } else {
            float a = atan(uv.y, uv.x);
            d = length(uv) * (0.8 + 0.2 * cos(a * 5.0 + seconds));
        }

        // Aici definim culoarea de bază a modelului
        vec3 col = 0.5 + 0.5 * cos(seconds + uv0.xyx + vec3(random(patternType), 2.0, 4.0));
        
        d = sin(d * 8.0 + seconds) / 8.0;
        d = abs(d);
        d = pow(0.01 / d, 1.2);
        
        // Adunăm lumina în accumulator
        colorAccumulator += col * d;
    }

    // --- AICI FACEM MAGIA DE "ESTOMPARE" ---
    
    // 1. Calculăm luminanța (cât de strălucitor e pixelul)
    float lum = dot(colorAccumulator, vec3(0.299, 0.587, 0.114));
    
    // 2. Dezaturăm (90% gri) și scădem intensitatea la 15% (0.15)
    // Astfel modelul se vede, dar e "în ceață" în fundal
    vec3 finalRGB = mix(colorAccumulator, vec3(lum), 0.9) * 0.15;
    
    finalColor = vec4(finalRGB * transition, 1.0);
}
