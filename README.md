# ⚡ BIO-GLITCH: OVERLOAD

![License](https://img.shields.io/badge/license-MIT-blue.svg)
![C++](https://img.shields.io/badge/C%2B%2B-17-orange.svg)
![Framework](https://img.shields.io/badge/Library-Raylib-red.svg)

**BIO-GLITCH: OVERLOAD** este un shooter de supraviețuire minimalist, cu o estetică **Cyberpunk / Synthwave**, construit de la zero în C++. Jucătorul controlează un nucleu digital care trebuie să elimine dronele corupte într-un mediu instabil, vizualizat printr-un shader post-procesare de tip glitch.

---

## 📸 Prezentare Vizuală
> *Aici poți adăuga un screenshot sau un GIF cu jocul tău după ce îl urci pe GitHub!*
> `![Gameplay](bioglitch.png)`

## ✨ Caracteristici Principale
* **🔵 Sistem de Particule & Glow:** Efecte neon realizate prin layering de culori și transparență (Alpha Blending).
* **📈 Dificultate Dinamică (Scaling):** Viteza inamicilor crește progresiv la fiecare prag de 10.000 de puncte, menținând un echilibru între provocare și relaxare.
* **🛡️ Knockback Engine:** Mecanică de ricoșeu la coliziune pentru a preveni moartea instantanee și a permite gameplay strategic.
* **💾 Leaderboard Sistem:** Clasament local care sortează sesiunile în funcție de scor.
* **📺 Retro Shader:** Fundal generat procedural prin GLSL (OpenSSL Shaders) pentru un look autentic de terminal distorsionat.

---

## 🛠️ Instalare și Compilare (Linux/Ubuntu)

Proiectul folosește **CMake** pentru un build generic, independent de calea fișierelor pe disc.

### 1. Dependințe
Asigură-te că ai `raylib` instalat pe sistem:
```bash
sudo apt install libraylib-dev