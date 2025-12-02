#ifndef OPENGLWINDOW_H
#define OPENGLWINDOW_H

// GL Includes
#include "GL/glew.h"
#include "GLFW/glfw3.h"

// GLM Mathematics
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Ring.h"   // <-- SUDAH ADA, BAGUS

// ImGui
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "PlanetInfo.h"

// Std. Includes
#include <string>
#include <map>

// Tambah ShaderProgram karena ring butuh shader  <<< RING
#include "ShaderProgram.h"
// Tambah loader texture (kalau kamu pakai)  <<< RING
#include "Texture.h"

class OpenGLWindow
{
private:
	GLFWwindow* window;
	int width;
	int height;
	std::string windowTitle;
	bool fullScreen;
	glm::mat4 projectionMatrix;
	bool showPlanetInfo;
	int selectedPlanet;
	std::map<int, PlanetData> planetDB;
	bool isPaused;
	float cameraAngle;
	float cameraElevation;
	bool showWelcomeScreen;
	float welcomeAlpha;

	// ================================
	// 🔵 ADD BAGIAN RING DI SINI
	// ================================
	ShaderProgram ringShader;   // <<< RING
	Ring* ring = nullptr;       // <<< RING
	GLuint ringTexture = 0;     // <<< RING
	// ================================

public:
	OpenGLWindow() : window(nullptr), width(800), height(600),
		windowTitle("OpenGL Window"), fullScreen(false),
		showPlanetInfo(false), selectedPlanet(-1),
		isPaused(false), cameraAngle(0.0f), cameraElevation(30.0f),
		showWelcomeScreen(true), welcomeAlpha(0.0f),
		ring(nullptr), ringTexture(0) // <<< RING (optional)
	{
	}
	~OpenGLWindow();

	// Window management
	bool createWindow(int width, int height, std::string windowTitle, bool showfullScreen = false);
	void runApp();
	void renderScene();
	void initializeScene();

	// Utility functions	
	void showFPS();
	void onWindowSizeChanged();
	void doMovement();

	// Getters
	GLFWwindow* getWindow() const { return window; }
	glm::mat4 getProjectionMatrix() const { return projectionMatrix; }

	// Callbacks
	static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mode);
	static void mouse_callback(GLFWwindow* window, double xpos, double ypos);
	static void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
};

#endif // OPENGLWINDOW_H
