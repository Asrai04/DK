#include <raylib.h>

int main(void)
{
    const int screenWidth = 1000;
    const int screenHeight = 800;
    
    InitWindow(screenWidth, screenHeight, "DK Game - Con Imagen");
    
    // Cargar la imagen desde la ruta correcta
    Image imagen = LoadImage("interfaz-c/src/Negro.png");
    
    Texture2D texturaPersonaje = {0};
    
    // Verificar si se cargó correctamente
    if (imagen.data != 0) {
        texturaPersonaje = LoadTextureFromImage(imagen);
        UnloadImage(imagen);
        TraceLog(LOG_INFO, "Imagen cargada correctamente");
    } else {
        TraceLog(LOG_WARNING, "No se pudo cargar la imagen. Usando cuadrado generado");
        // Fallback: crear cuadrado negro
        imagen = GenImageColor(80, 80, BLACK);
        texturaPersonaje = LoadTextureFromImage(imagen);
        UnloadImage(imagen);
    }
    
    SetTargetFPS(60);
    
    // Posición inicial centrada
    Vector2 posicionPersonaje = { 
        screenWidth/2 - texturaPersonaje.width/2, 
        screenHeight/2 - texturaPersonaje.height/2 
    };
    
    while (!WindowShouldClose())
    {
        // Movimiento con flechas
        if (IsKeyDown(KEY_RIGHT)) posicionPersonaje.x += 2.0f;
        if (IsKeyDown(KEY_LEFT)) posicionPersonaje.x -= 2.0f;
        if (IsKeyDown(KEY_UP)) posicionPersonaje.y -= 2.0f;
        if (IsKeyDown(KEY_DOWN)) posicionPersonaje.y += 2.0f;
        
        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawText("¡DK Game con Imagen Real!", 230, 50, 20, MAROON);
            DrawText("Usa las flechas para mover el personaje", 180, 80, 18, DARKBLUE);
            
            // Dibujar la textura
            DrawTextureV(texturaPersonaje, posicionPersonaje, WHITE);
            
            // Mostrar información de la imagen
            DrawText(TextFormat("Posición: %.0f, %.0f", posicionPersonaje.x, posicionPersonaje.y), 10, 400, 16, DARKGRAY);
            DrawText(TextFormat("Tamaño: %dx%d", texturaPersonaje.width, texturaPersonaje.height), 10, 420, 16, DARKGRAY);
            
            DrawFPS(10, 10);
        EndDrawing();
    }
    
    // Liberar recursos
    UnloadTexture(texturaPersonaje);
    CloseWindow();
    
    return 0;
}