#include <string>
#include <chrono>
#include <GLFW/glfw3.h>
#include <iostream>

#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"
#include "suffix_array/search.h"
#include "Linear_Search/L_search.h"

#define STB_IMAGE_IMPLEMENTATION
#include "image_resources/stb_image.h"

struct TextureData
{
    GLuint id;
    int width;
    int height;
};

TextureData LoadTexture(const char* filename)
{
    TextureData result{};

    int width, height, channels;

    stbi_set_flip_vertically_on_load(false);

    unsigned char* data =
        stbi_load(filename, &width, &height, &channels, 4);

    if (!data)
        return result;

    glGenTextures(1, &result.id);
    glBindTexture(GL_TEXTURE_2D, result.id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA,
        width,
        height,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        data
    );

    stbi_image_free(data);

    result.width = width;
    result.height = height;

    return result;
}

int main()
{
    Search suffixSearch("../suffix_array/text.bin", "../suffix_array/suffixes.bin", "../suffix_array/entry_starts.bin");
    L_search linearSearch("../Linear_Search/clean_dictionary.csv");

    glfwInit();

    GLFWwindow* window =
        glfwCreateWindow(
            900,
            600,
            "Dictionary App",
            nullptr,
            nullptr);

    glfwMakeContextCurrent(window);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGui_ImplGlfw_InitForOpenGL(
        window,
        true);

    ImGui_ImplOpenGL3_Init("#version 130");
    ImGui::GetIO().IniFilename = NULL;

    TextureData LinearVsSuffix =
    LoadTexture("../image_resources/LinearVsSuffix.png");

    TextureData PerformanceImprovement =
    LoadTexture("../image_resources/PerformanceImprovement.png");

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("Dictionary");
        if (ImGui::BeginTabBar("SearchTabs"))
        {

            if (ImGui::BeginTabItem("Suffix Search"))
            {
                static char suffixWord[128] = "";
                static std::vector<Entry> suffixResults;
                static double suffixTime = 0.0;

                ImGui::InputText(
                    "##SuffixWord",
                    suffixWord,
                    IM_ARRAYSIZE(suffixWord));

                if (ImGui::Button("Search Suffix"))
                {
                    auto suffix_start = std::chrono::high_resolution_clock::now();

                    suffixResults =
                        suffixSearch.formatResults(
                            suffixSearch.find(suffixWord));

                    auto suffix_end = std::chrono::high_resolution_clock::now();

                    suffixTime =
                        std::chrono::duration<double, std::milli>(
                            suffix_end - suffix_start).count();
                }

                ImGui::SameLine();
                ImGui::Text("Time: %.3f ms", suffixTime);

                ImGui::Separator();

                if (suffixResults.empty())
                {
                    ImGui::Text("Results will appear here");
                }
                else
                {
                    for (const Entry& entry : suffixResults)
                    {
                        ImGui::Text("%s", entry.word.c_str());

                        ImGui::Indent();
                        ImGui::TextWrapped(
                            "%s",
                            entry.definition.c_str());
                        ImGui::Unindent();

                        ImGui::Separator();
                    }
                }

                ImGui::EndTabItem();
            }

            if (ImGui::BeginTabItem("Linear Search"))
            {
                static char linearWord[128] = "";
                static std::vector<LinearEntry> linearResults;
                static double linearTime = 0.0;

                ImGui::InputText(
                    "##LinearWord",
                    linearWord,
                    IM_ARRAYSIZE(linearWord));

                if (ImGui::Button("Search Linear"))
                {
                    auto linear_start = std::chrono::high_resolution_clock::now();
                    linearResults = linearSearch.format_results(linearSearch.find(linearWord));
                    auto linear_end = std::chrono::high_resolution_clock::now();

                    linearTime =
                        std::chrono::duration<double, std::milli>(
                            linear_end - linear_start).count();
            
                }
                ImGui::SameLine();
                ImGui::Text("Time: %.3f ms", linearTime);

                ImGui::Separator();

                if (linearResults.empty())
                {
                    ImGui::Text("Results will appear here");
                }
                else
                {
                    for (const LinearEntry& entry : linearResults)
                    {
                        ImGui::Text("%s", entry.word.c_str());

                        ImGui::Indent();
                        ImGui::TextWrapped(
                            "%s",
                            entry.definition.c_str());
                        ImGui::Unindent();

                        ImGui::Separator();
                    }
                }

                ImGui::EndTabItem();
            }
            
            if (ImGui::BeginTabItem("Performance"))
            {
                ImGui::SetWindowFontScale(1.5f);
                ImGui::Text("Search Performance Metrics");
                ImGui::SetWindowFontScale(1.0f);

                ImGui::Spacing();

                ImGui::Text("Linear Search vs. Suffix Array Search");
                float maxWidth = 700.0f;

                float scale =
                    maxWidth / LinearVsSuffix.width;

                ImGui::Image(
                    (ImTextureID)(intptr_t)LinearVsSuffix.id,
                    ImVec2(
                        LinearVsSuffix.width * scale,
                        LinearVsSuffix.height * scale
                    )
                );

                ImGui::Text(" ");
                ImGui::Text("Performance Improvement");
                scale =
                    maxWidth / PerformanceImprovement.width;

                ImGui::Image(
                    (ImTextureID)(intptr_t)PerformanceImprovement.id,
                    ImVec2(
                        PerformanceImprovement.width * scale,
                        PerformanceImprovement.height * scale
                    )
                );

                ImGui::Separator();
                ImGui::TextWrapped(
                    "Charts were generated from cleaned benchmark data. "
                    "The complete dataset and clean spreadsheet are available in the project README."
                );
                
                ImGui::EndTabItem();
            }
            ImGui::EndTabBar();
        }
        ImGui::End();

        ImGui::Render();

        int display_w;
        int display_h;

        glfwGetFramebufferSize(
            window,
            &display_w,
            &display_h);

        glViewport(
            0,
            0,
            display_w,
            display_h);

        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplOpenGL3_RenderDrawData(
            ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    glDeleteTextures(1, &LinearVsSuffix.id);
    glDeleteTextures(1, &PerformanceImprovement.id);
    return 0;
}