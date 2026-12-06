
#include <editor/editor.h>
#include <imgui.h>
#include <imgui_internal.h>
#include <own/player.h>
#include <own/enemy.h>
#include <iostream>

// Coordenadas normalizadas del juego (-1 a 1)
float Enemy::mv_path_x[64][3] = {
-0.2, 0.2, 0.5,
-0.2, 0.2, 0.5,
-0.2, 0.2, 0.5,
};
float Enemy::mv_path_y[64][3] = {
0.5, 0.5, 0,
0.5, 0.5, 0,
0.5, 0.5, 0,
};
float Enemy::mv_path_t[64] = {1,.2,1};
using namespace Enemy;

int mv_path_init=0, mv_path_length=3,mv_path_cur=0;
int mv_path_anim = mv_path_init;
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

void BezierGUI() {

    ImDrawList* draw_list = ImGui::GetBackgroundDrawList();

    ImGuiIO& io = ImGui::GetIO();

    ImVec2 ds = io.DisplaySize;
    ImVec2 mouse_pos = io.MousePos;

    static int active_point = -1;

    const float grab_radius = 12.0f;

    mv_path_cur += 
        ImGui::IsKeyPressed(ImGuiKey_K) 
        - ImGui::IsKeyPressed(ImGuiKey_J);

    mv_path_cur = std::max(
        mv_path_init,
        std::min(
            mv_path_cur,
            mv_path_init+mv_path_length-1)
    );

    // Convertir los puntos del juego a pantalla
    ImVec2 gui_pts[4];

    ImVec2 p0 = stPos;

    for (int i = mv_path_init; i < mv_path_cur; i++) {
        p0.x += mv_path_x[i][2];
        p0.y += mv_path_y[i][2];
    }

    gui_pts[0] = toGUICoord(p0.x, p0.y, ds);

    for (int i = 1; i < 4; i++) {
        gui_pts[i] = toGUICoord(
            p0.x + mv_path_x[mv_path_cur][i - 1],
            p0.y + mv_path_y[mv_path_cur][i - 1],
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
            float x = p0.x;
            float y = p0.y;
    
            toGameCoord(x, y, mouse_pos, ds);

            mv_path_x[mv_path_cur][active_point - 1] = x - p0.x;
            mv_path_y[mv_path_cur][active_point - 1] = y - p0.y;

            if (ImGui::IsKeyDown(ImGuiKey_LeftCtrl)) {
                if (active_point == 1&&mv_path_cur!=mv_path_init) {
                    mv_path_x[mv_path_cur - 1][1] =
                        mv_path_x[mv_path_cur - 1][2]
                        - x + p0.x;
                    mv_path_y[mv_path_cur - 1][1] =
                        mv_path_y[mv_path_cur - 1][2]
                        - y + p0.y;
                }else if (active_point == 2 && mv_path_cur != mv_path_init+mv_path_length) {
                    mv_path_x[mv_path_cur + 1][0] =
                        mv_path_x[mv_path_cur][2] - x + p0.x;

                    mv_path_y[mv_path_cur + 1][0] =
                        mv_path_y[mv_path_cur][2] - y + p0.y;
                }
            }
        }
        else {
            ImVec2 old_p0 = p0;

            toGameCoord(p0.x, p0.y, mouse_pos, ds);

            float dx = p0.x - old_p0.x;
            float dy = p0.y - old_p0.y;

            if (!ImGui::IsKeyDown(ImGuiKey_LeftCtrl)) {
                for (int i = 0; i < 3; i++) {
                    mv_path_x[mv_path_cur][i] -= dx;
                    mv_path_y[mv_path_cur][i] -= dy;
                }
            }

            if (mv_path_cur == 0) {
                stPos = p0;
            }
            else {
                mv_path_x[mv_path_cur - 1][2] += dx;
                mv_path_y[mv_path_cur - 1][2] += dy;
            }
        }
    }

    if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
        active_point = -1;
    }

    prevStPos = stPos;
    for (size_t i = mv_path_init; i < mv_path_length; i++)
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

    static float editor_time = 0;
    editor_time += 1.0 / 60.0/mv_path_t[mv_path_anim];

    if (editor_time > 1) {
        editor_time -= 1;
        mv_path_anim++;
        if (mv_path_anim == mv_path_init + mv_path_length)
            mv_path_anim = mv_path_init;
    }


    prevStPos = stPos;
    for (size_t i = mv_path_init; i < mv_path_anim; i++)
    {
        prevStPos = ImVec2(
            prevStPos.x + mv_path_x[i][2],
            prevStPos.y + mv_path_y[i][2]
        );
    }
    /*
    float arrX[4] = {
        prevStPos.x,
        prevStPos.x + mv_path_x[mv_path_anim][0],
        prevStPos.x + mv_path_x[mv_path_anim][1],
        prevStPos.x + mv_path_x[mv_path_anim][2],
    };
    Enemy::test_x = calc_bez(editor_time, arrX);
    float arrY[4] = {
        prevStPos.y,
        prevStPos.y + mv_path_y[mv_path_anim][0],
        prevStPos.y + mv_path_y[mv_path_anim][1],
        prevStPos.y + mv_path_y[mv_path_anim][2],
    };
    Enemy::test_y = calc_bez(editor_time, arrY);*/
}

void ImGuiLoop() {
    BezierGUI();
}
