#pragma once
// =============================================================================
// HUD.h
// Dibuja texto en pantalla usando glutBitmapCharacter (req. 11).
// Incluye estado del tanque, controles y modo actual.
// =============================================================================
#include <GL/freeglut.h>
#include <string>

class HUD {
public:
    int windowW = 800, windowH = 600;

    // Dibuja todos los overlays de texto
    void draw(bool walking, bool talking, bool lightOn,
              int transformMode, const std::string& selectedPart,
              float shootCD) {
        // Cambiar a proyección ortogonal 2D
        glDisable(GL_DEPTH_TEST);
        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        gluOrtho2D(0, windowW, 0, windowH);
        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();

        // Título
        drawText(10, windowH - 24, "TANK TRANSFORMER", 1.0f, 0.85f, 0.1f);

        // Modo actual
        std::string modes[] = {"TANQUE","AUTO","AVION","BARCO"};
        drawText(10, windowH - 46, "Modo: " + modes[transformMode], 0.7f, 1.0f, 0.5f);

        // Estado
        if (walking)  drawText(10, windowH - 68, "[CAMINANDO]", 0.4f, 1.0f, 0.4f);
        if (talking)  drawText(10, windowH - 90, "[HABLANDO]",  1.0f, 0.9f, 0.3f);
        if (lightOn)  drawText(10, windowH -112, "[LUZ ON]",    1.0f, 1.0f, 0.2f);
        if (!selectedPart.empty())
            drawText(10, windowH -134, "Seleccionado: " + selectedPart, 0.3f, 0.8f, 1.0f);
        if (shootCD > 0)
            drawText(10, windowH -156, "Recargando...", 1.0f, 0.4f, 0.2f);

        // Controles (esquina inferior izquierda)
        int y = 10;
        int dy = 18;
        glColor3f(0.9f, 0.9f, 0.9f);
        drawText(10, y + dy*9, "-- CONTROLES --", 0.8f, 0.8f, 0.8f);
        drawText(10, y + dy*8, "W/S: Caminar / Parar",     0.7f,0.7f,0.7f);
        drawText(10, y + dy*7, "A/D: Rotar torreta",       0.7f,0.7f,0.7f);
        drawText(10, y + dy*6, "Q/E: Elevar cañon",        0.7f,0.7f,0.7f);
        drawText(10, y + dy*5, "H:   Abrir escotilla",     0.7f,0.7f,0.7f);
        drawText(10, y + dy*4, "G:   Saludar/Hablar",      0.7f,0.7f,0.7f);
        drawText(10, y + dy*3, "F:   Disparar",            0.7f,0.7f,0.7f);
        drawText(10, y + dy*2, "1-4: Transformar",         0.7f,0.7f,0.7f);
        drawText(10, y + dy*1, "C:   Cambiar color",       0.7f,0.7f,0.7f);
        drawText(10, y + dy*0, "Drag: Rotar camara",       0.7f,0.7f,0.7f);

        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();
        glEnable(GL_DEPTH_TEST);
    }

private:
    void drawText(int x, int y, const std::string& text,
                  float r, float g, float b) {
        glColor3f(r, g, b);
        glRasterPos2i(x, y);
        for (char c : text)
            glutBitmapCharacter(GLUT_BITMAP_8_BY_13, c);
    }
};
