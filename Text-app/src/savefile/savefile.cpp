#include <iostream>
#include "savetwo/savetwo.h"
#include "ImGuiFileDialog.h"

#include <fstream>
#include <filesystem>
#include <shlobj.h> // needed for the windows documents path
#include <GLFW/glfw3.h>

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include <imgui_stdlib.h>
#include <string>

void beforButtonPress(IGFD::FileDialogConfig config);
void afterButtonPress(std::string text);

int main2( std::string text)
{

    bool opened = true;

    // Initialize GLFW
    if (!glfwInit())
        return -1;

    // Create window + OpenGL context
    GLFWwindow* window2 = glfwCreateWindow(640, 480, "Save To", NULL, NULL);
    if (!window2)
    {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window2);

    // Set background color
    glClearColor(0.2f, 0.3f, 0.4f, 1.0f);
    //black color


    // Setup Dear ImGui context (AFTER OpenGL context is ready)
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;

    // Setup Platform/Renderer bindings
    ImGui_ImplGlfw_InitForOpenGL(window2, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    // Setup style
    ImGui::StyleColorsDark();

    // Main loop
    while (!glfwWindowShouldClose(window2))
    {
        glfwPollEvents();

        // Start ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Clear screen
        glClear(GL_COLOR_BUFFER_BIT);

        //this is a dynamicText , size limited by user ram
        static std::string text = "";

        // Get the total size of the display
        ImVec2 fullScreenSize = ImGui::GetIO().DisplaySize;
        // Force the next window to be at the absolute top-left corner
        ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));
        // Set the window to use that size
        ImGui::SetNextWindowSize(fullScreenSize);

        // Build ImGui UI
        if (ImGui::Begin("##saveTo", &opened, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBackground)) {
            //create the config object
            IGFD::FileDialogConfig config;

			beforButtonPress(config);
		
			ImGuiFileDialog::Instance()->OpenDialog("SaveFileDlyKey", "Choose Location", ".txt", config);
			
            //size of the save window
            ImVec2 minSize = ImVec2(400, 300);
            ImVec2 maxSize = ImVec2(1200, 800); // or a very large number for no limit

            //display the dialog ( must be called every frame while open
            if (ImGuiFileDialog::Instance()->Display("SaveFileDlyKey", ImGuiWindowFlags_NoCollapse, minSize, maxSize)) {
                std::string filePathName = ImGuiFileDialog::Instance()->GetFilePathName();

                //save your data to the chosen path
                std::ofstream outFile(filePathName);
                if (outFile.is_open()) {
                    outFile << text << std::endl;
                    outFile.close();
                }


                //close the dialog
                ImGuiFileDialog::Instance()->Close();
            }

        } ImGui::End();
 

        // Render ImGui
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        // Swap buffers
        glfwSwapBuffers(window2);
    }

    // Cleanup
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwTerminate();

    return 0;
}

void beforButtonPress(IGFD::FileDialogConfig config){
            //create the config object
           
			//set the configuration details
			config.path = "."; // starting directory
			config.fileName = "MyFile.txt"; //default filename
			config.countSelectionMax = 1; //only allow one file
			
}

