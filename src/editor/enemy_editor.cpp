
#include <editor/editor.h>
#include <imgui.h>
#include <imgui_internal.h>
#include <own/player.h>
#include <own/enemy.h>
#include <iostream>

// Coordenadas normalizadas del juego (-1 a 1)
float mv_path_x[64][3] = {
-0.2, 0.2, 0.5,
-0.2, 0.2, 0.5,
-0.2, 0.2, 0.5,
};
float mv_path_y[64][3] = {
0.5, 0.5, 0,
0.5, 0.5, 0,
0.5, 0.5, 0,
};
int mv_path_init=0, mv_path_lenght=3,mv_path_cur=0;
ImVec2 stPos = { 0,0 }, prevStPos = {0,0};

// Juego -> pantalla (píxeles)
ImVec2 toGUICoord(float x, float y, ImVec2 display_size) {
    return ImVec2(
        (x + 1.0f) * 0.5f * display_size.x,
        (1.0f - y) * 0.5f * display_size.y
    );
}

// Pantalla (píxeles) -> juego
void toGameCoord(float& x, float& y, ImVec2 v, ImVec2 display_size) {
    x = 2.0f * v.x / display_size.x - 1.0f;
    y = 1.0f - 2.0f * v.y / display_size.y;
}

float calc_bez(float t, float p[4]) {
    float c = 1 - t;
    return p[0] * c * c * c + p[1] * c * c * t * 3.f + p[2] * c * t * t * 3.f + p[3] * t * t * t;
}

void BezierGUI() {
    static float editor_time = 0;
    editor_time += 1.0 / 60.0;
    if (editor_time > 1)editor_time -= 1;

    ImDrawList* draw_list = ImGui::GetBackgroundDrawList();

    ImGuiIO& io = ImGui::GetIO();

    ImVec2 ds = io.DisplaySize;
    ImVec2 mouse_pos = io.MousePos;

    static int active_point = -1;

    const float grab_radius = 12.0f;

    // Convertir los puntos del juego a pantalla
    ImVec2 gui_pts[4];

    float& x_target = mv_path_cur == 0 ? stPos.x : mv_path_x[mv_path_cur - 1][2],
        & y_target = mv_path_cur == 0 ? stPos.y : mv_path_y[mv_path_cur - 1][2];
    gui_pts[0] = toGUICoord(
        x_target,
        y_target,
        ds
    );

    for (int i = 1; i < 4; i++) {
        gui_pts[i] = toGUICoord(
            mv_path_x[mv_path_cur][i-1],
            mv_path_y[mv_path_cur][i-1],
            ds
        );
    }

    // Detectar selección y movimiento
    if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
        active_point = -1;

        for (int i = 0; i < 4; i++) {
            float dx = mouse_pos.x - gui_pts[i].x;
            float dy = mouse_pos.y - gui_pts[i].y;

            if (dx * dx + dy * dy <= grab_radius * grab_radius) {
                active_point = i;
                break;
            }
        }
    }

    if (ImGui::IsMouseDown(ImGuiMouseButton_Left) && active_point != -1) {
        if (active_point != 0) {
            toGameCoord(
                mv_path_x[mv_path_cur][active_point-1],
                mv_path_y[mv_path_cur][active_point-1],
                mouse_pos,
                ds
            );

            // Actualizar la posición en pantalla
            gui_pts[active_point] = toGUICoord(
                mv_path_x[mv_path_cur][active_point-1],
                mv_path_y[mv_path_cur][active_point-1],
                ds
            );
        }
        else {
            float &x_target = mv_path_cur == 0 ? stPos.x : mv_path_x[mv_path_cur - 1][2],
                &y_target = mv_path_cur == 0 ? stPos.y : mv_path_y[mv_path_cur - 1][2];

            toGameCoord(
                x_target,
                y_target,
                mouse_pos,
                ds
            );

            // Actualizar la posición en pantalla
            gui_pts[active_point] = toGUICoord(
                x_target,
                y_target,
                ds
            );
        }
    }

    if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
        active_point = -1;
    }

    prevStPos = stPos;
    for (size_t i = mv_path_init; i < mv_path_lenght; i++)
    {
        gui_pts[0] = toGUICoord(prevStPos.x, prevStPos.y, ds);
        for (size_t j = 1; j < 4; j++)
        {
            gui_pts[j] = toGUICoord(
                mv_path_x[i][j-1] + prevStPos.x,
                mv_path_y[i][j-1] + prevStPos.y,
                ds
            );
        }

        if (i == mv_path_cur) {
            // Líneas de control
            draw_list->AddLine(
                gui_pts[0], gui_pts[1],
                IM_COL32(150, 150, 150, 180), 1.5f
            );

            draw_list->AddLine(
                gui_pts[2], gui_pts[3],
                IM_COL32(150, 150, 150, 180), 1.5f
            );
            // Puntos de control
            for (int j = 0; j < 4; j++) {
                ImU32 color = (j == 0 || j == 3)
                    ? IM_COL32(255, 50, 50, 255)
                    : IM_COL32(50, 255, 50, 255);

                float radius = (active_point == j) ? 8.0f : 5.0f;

                draw_list->AddCircleFilled(
                    gui_pts[j],
                    radius,
                    color
                );
            }
        }

        // Curva Bézier
        draw_list->AddBezierCubic(
            gui_pts[0],
            gui_pts[1],
            gui_pts[2],
            gui_pts[3],
            IM_COL32(255, 215, 0, 255),
            4.0f
        );
        prevStPos = ImVec2(
            prevStPos.x + mv_path_x[i][2],
            prevStPos.y + mv_path_y[i][2]
        );
    }
    

    // Mouse en coordenadas del juego
    toGameCoord(pl_x, pl_y, mouse_pos, ds);
    float arrX[4] = {
        stPos.x,
        mv_path_x[mv_path_cur][0],
        mv_path_x[mv_path_cur][1],
        mv_path_x[mv_path_cur][2],
    };
    Enemy::test_x = calc_bez(editor_time, arrX);
    float arrY[4] = {
        stPos.y,
        mv_path_y[mv_path_cur][0],
        mv_path_y[mv_path_cur][1],
        mv_path_y[mv_path_cur][2],
    };
    Enemy::test_y = calc_bez(editor_time, arrY);
}

void ImGuiLoop() {
    BezierGUI();
}
