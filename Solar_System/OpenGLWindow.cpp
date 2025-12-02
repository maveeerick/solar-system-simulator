// GL Includes
#include "GL/glew.h"
#include "GLFW/glfw3.h"

// GLM Mathematics
#include <glm/gtc/matrix_transform.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// SOIL
#include <SOIL/SOIL.h>

// ImGui
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

// Audio library includes
//#include "audiere.h"

// Other includes
#include "OpenGLWindow.h"
#include "Shader.h"
#include "ShaderProgram.h"
#include "Camera.h"
#include "Sphere.h"
#include "Ring.h"
#include "Texture.h"
#include "BufferObjects.h"

// Std. Includes
#include <iostream>
#include <sstream>

bool g_showPlanetInfo = false;
int g_selectedPlanet = -1;
bool g_showWelcomeScreen = true;


//Camera
Camera camera;
GLfloat lastX = 400, lastY = 300;
bool firstMouse = true;
enum Planets {
	Mercury, Venus, Earth,
	Moon, Mars, Jupiter,
	Saturn, Uranus, Neptune,
	Space
};

Planets PlanetViewe;

// Keys buffer
bool keys[1024];

// Shader Program
ShaderProgram planetsSheProg;
ShaderProgram sunSheProg;

// Deltatime
GLfloat deltaTime = 0.0f;	  // Time between current frame and previous frame
GLfloat previousFrame = 0.0f; // Time of last frame


// Planets
Sphere sun(2);
Sphere mercury(0.06);
Sphere venus(0.16);
Sphere earth(0.18);
Sphere moon(0.08);
Sphere mars(0.1);
Sphere jupiter(0.6);
Sphere saturn(0.45);
Sphere uranus(0.225);
Sphere neptune(0.225);
Sphere skyBox(100);
Ring saturnRing(
	0.48f,
	0.85f,
	0.03f,
	glm::vec3(0, 0, 0),
	256
);

// Textures
Texture sunTexture("..\\textures\\sun.jpg");
Texture mercuryTexture("..\\textures\\mercury.jpg");
Texture venusTexture("..\\textures\\venus.jpg");
Texture earthTexture("..\\textures\\earth_daymap.jpg");
Texture moonTexture("..\\textures\\moon.jpg");
Texture marsTexture("..\\textures\\mars.jpg");
Texture jupiterTexture("..\\textures\\jupiter.jpg");
Texture saturnTexture("..\\textures\\saturn.jpg");
Texture uranusTexture("..\\textures\\uranus.jpg");
Texture neptuneTexture("..\\textures\\neptune.jpg");
Texture skyBoxTexture("..\\textures\\sky_box.jpg");
Texture saturnRingTexture("..\\textures\\ring.png");

bool OpenGLWindow::createWindow(int width, int height, std::string windowTitle, bool showfullScreen)
{
	// Init GLFW
	if (!glfwInit())
	{
		std::cerr << "ERROR::GLFW initialisation failed!" << std::endl;
		glfwTerminate();
		return false;
	}

	// Set all the required options for GLFW
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	//glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);


	this->width = width;
	this->height = height;
	this->windowTitle = windowTitle;

	fullScreen = showfullScreen;
	if (showfullScreen)
	{
		GLFWmonitor* monitor = glfwGetPrimaryMonitor();
		const GLFWvidmode* vidMode = glfwGetVideoMode(monitor);
		if (vidMode != nullptr)
		{
			window = glfwCreateWindow(vidMode->width, vidMode->height, windowTitle.c_str(), monitor, nullptr);
		}
	}
	else
	{
		this->window = glfwCreateWindow(width, height, windowTitle.c_str(), nullptr, nullptr);
	}



	if (window == nullptr)
	{
		std::cerr << "ERROR::Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return false;
	}

	glfwMakeContextCurrent(this->window);
	glfwSetKeyCallback(this->window, this->key_callback);
	glfwSetScrollCallback(window, this->scroll_callback);
	glfwSetCursorPosCallback(window, this->mouse_callback);
	// Set this to true so GLEW knows to use a modern approach to retrieving function pointers and extensions
	glewExperimental = GL_TRUE;
	// Initialize GLEW to setup the OpenGL Function pointers
	if (glewInit() != GLEW_OK)
	{
		std::cerr << "ERROR::Failed to initialize GLEW" << std::endl;
		return false;
	}

	// ============ IMGUI INITIALIZATION ============
	// Setup Dear ImGui context
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;

	// Setup Dear ImGui style
	ImGui::StyleColorsDark();

	io.FontGlobalScale = 1.8f;

	// Setup Platform/Renderer backends
	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init("#version 330 core");

	std::cout << "ImGui initialized successfully!" << std::endl;
	// ============ END IMGUI INITIALIZATION ============
	planetDB = getPlanetDatabase();
	std::cout << "Planet database loaded!" << std::endl;

	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	// Define the viewport dimensions
	glfwGetFramebufferSize(window, &this->width, &this->height);
	glViewport(0, 0, this->width, this->height);
	return true;
}

void OpenGLWindow::key_callback(GLFWwindow* window, int key, int scancode, int action, int mode)
{
	std::cout << key << std::endl;
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
		glfwSetWindowShouldClose(window, GL_TRUE);

	if (key >= 0 && key < 1024)
	{
		if (action == GLFW_PRESS)
			keys[key] = true;
		else if (action == GLFW_RELEASE)
			keys[key] = false;
	}


	//if (key == GLFW_KEY_0 && action == GLFW_PRESS)
	//{
	//	glViewport(0, 0, 800, 600);
	//	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
	//}

	// ============ TAMBAHKAN DARI SINI ============
	// Trigger planet info with number keys
	// Trigger planet info with number keys
	extern bool g_showPlanetInfo;
	extern int g_selectedPlanet;

	if (action == GLFW_PRESS)
	{
		// Angka 1-9 untuk planet
		if (key >= GLFW_KEY_1 && key <= GLFW_KEY_9)
		{
			g_selectedPlanet = key - GLFW_KEY_0;
			g_showPlanetInfo = true;
		}

		// Angka 0 untuk free camera (tutup info)
		if (key == GLFW_KEY_0)
		{
			g_showPlanetInfo = false; // Tutup info planet
		}

		// Tombol M untuk info Matahari
		if (key == GLFW_KEY_M)
		{
			g_selectedPlanet = 0; // Index 0 = Matahari
			g_showPlanetInfo = true;
		}
	}
	// ============ SAMPAI SINI ============

}

static void DrawCenteredLine(float alpha)
{
	float width = ImGui::GetWindowSize().x - 40.0f; // margin kiri-kanan biar rapi
	int chars = (int)(width / ImGui::CalcTextSize("=").x);

	std::string line(chars, '=');

	ImGui::SetCursorPosX((ImGui::GetWindowSize().x - ImGui::CalcTextSize(line.c_str()).x) * 0.5f);
	ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.3f, 0.7f, 1.0f, alpha));
	ImGui::Text("%s", line.c_str());
	ImGui::PopStyleColor();
}

void OpenGLWindow::doMovement()
{
	// Sync global planet info flags
	extern bool g_showPlanetInfo;
	extern int g_selectedPlanet;

	if (g_showPlanetInfo)
	{
		showPlanetInfo = true;
		selectedPlanet = g_selectedPlanet;
		g_showPlanetInfo = false;
	}

	// ============ KONTROL CAMERA SAAT PAUSE ============
	if (isPaused)
	{
		// Arrow keys untuk putar camera
		if (keys[GLFW_KEY_LEFT])
			cameraAngle -= 50.0f * deltaTime;
		if (keys[GLFW_KEY_RIGHT])
			cameraAngle += 50.0f * deltaTime;

		// ← TAMBAH INI
		if (keys[GLFW_KEY_UP])
			cameraElevation += 30.0f * deltaTime;
		if (keys[GLFW_KEY_DOWN])
			cameraElevation -= 30.0f * deltaTime;

		// Limit elevasi biar gak terbalik
		if (cameraElevation > 89.0f) cameraElevation = 89.0f;
		if (cameraElevation < -89.0f) cameraElevation = -89.0f;
	}
	else
	{
		// Camera controls normal (hanya saat tidak pause)
		if (keys[GLFW_KEY_W])
			camera.processKeyboard(FORWARD, deltaTime);
		if (keys[GLFW_KEY_S])
			camera.processKeyboard(BACKWARD, deltaTime);
		if (keys[GLFW_KEY_A])
			camera.processKeyboard(LEFT, deltaTime);
		if (keys[GLFW_KEY_D])
			camera.processKeyboard(RIGHT, deltaTime);
	}
	// ============ END ============

	// Lock camera ke Matahari
	if (keys[GLFW_KEY_M])
	{
		PlanetViewe = Planets::Space;
		isPaused = true; // Pause animasi
		cameraAngle = 0.0f; // Reset sudut
	}

	if (keys[GLFW_KEY_1])
	{
		PlanetViewe = Planets::Mercury;
		isPaused = true;
		cameraAngle = 0.0f;
		cameraElevation = 30.0f;
	}
	if (keys[GLFW_KEY_2])
	{
		PlanetViewe = Planets::Venus;
		isPaused = true;
		cameraAngle = 0.0f;
		cameraElevation = 30.0f;
	}
	if (keys[GLFW_KEY_3])
	{
		PlanetViewe = Planets::Earth;
		isPaused = true;
		cameraAngle = 0.0f;
		cameraElevation = 30.0f;
	}
	if (keys[GLFW_KEY_4])
	{
		PlanetViewe = Planets::Moon;
		isPaused = true;
		cameraAngle = 0.0f;
		cameraElevation = 30.0f;
	}
	if (keys[GLFW_KEY_5])
	{
		PlanetViewe = Planets::Mars;
		isPaused = true;
		cameraAngle = 0.0f;
		cameraElevation = 30.0f;
	}
	if (keys[GLFW_KEY_6])
	{
		PlanetViewe = Planets::Jupiter;
		isPaused = true;
		cameraAngle = 0.0f;
		cameraElevation = 30.0f;
	}
	if (keys[GLFW_KEY_7])
	{
		PlanetViewe = Planets::Saturn;
		isPaused = true;
		cameraAngle = 0.0f;
		cameraElevation = 30.0f;
	}
	if (keys[GLFW_KEY_8])
	{
		PlanetViewe = Planets::Uranus;
		isPaused = true;
		cameraAngle = 0.0f;
		cameraElevation = 30.0f;
	}
	if (keys[GLFW_KEY_9])
	{
		PlanetViewe = Planets::Neptune;
		isPaused = true;
		cameraAngle = 0.0f;
		cameraElevation = 30.0f;
	}
	if (keys[GLFW_KEY_0])
	{
		PlanetViewe = Planets::Space;
		isPaused = false; // Resume animasi
		showPlanetInfo = false;
	}
	extern bool g_showWelcomeScreen;
	if (keys[GLFW_KEY_ENTER])
	{
		g_showWelcomeScreen = false;
		showWelcomeScreen = false;
	}
	

}

void OpenGLWindow::showFPS()
{
	static double previousSeconds = 0.0;
	static int frameCount = 0;
	double deltaSeconds;
	// return number of seconds since GLFW started 
	double currentSeconds = glfwGetTime();

	deltaSeconds = currentSeconds - previousSeconds;

	//Limit test update 4 times per second
	if (deltaSeconds > 0.25)
	{
		previousSeconds = currentSeconds;
		double fps = (double)frameCount / deltaSeconds;
		double msPerFrame = 1000.0 / fps;

		std::ostringstream outs;
		outs << std::fixed
			<< windowTitle.c_str() << "   "
			<< "FPS: " << fps << "   "
			<< "Frame time: " << msPerFrame << " (ms)";
		glfwSetWindowTitle(window, outs.str().c_str());

		frameCount = 0;
	}

	frameCount++;
}

void OpenGLWindow::onWindowSizeChanged()
{
	int width, height;
	glfwGetWindowSize(this->window, &width, &height);
	projectionMatrix = glm::perspective(glm::radians(camera.getZoom()), float(width) / float(height), 0.5f, 1000.0f);
	glViewport(0, 0, width, height);
}

void OpenGLWindow::initializeScene()
{
	// Setup OpenGL options
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);  // ← TAMBAH INI
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	Shader vShader, fShader;
	vShader.loadShaderFromFile("..\\Shaders\\planet.vert", GL_VERTEX_SHADER);
	fShader.loadShaderFromFile("..\\Shaders\\planet.frag", GL_FRAGMENT_SHADER);

	if (!vShader.isShaderLoaded() || !fShader.isShaderLoaded())
	{
		return;
	}

	planetsSheProg.createProgram();
	planetsSheProg.addShaderToProgram(vShader);
	planetsSheProg.addShaderToProgram(fShader);
	vShader.deleteShader();
	fShader.deleteShader();

	if (!planetsSheProg.linkProgram())
	{
		return;
	}

	Shader vSunShader, fSunShader;
	vSunShader.loadShaderFromFile("..\\Shaders\\sun.vert", GL_VERTEX_SHADER);
	fSunShader.loadShaderFromFile("..\\Shaders\\sun.frag", GL_FRAGMENT_SHADER);

	if (!vSunShader.isShaderLoaded() || !fSunShader.isShaderLoaded())
	{
		std::cout << "==========" << std::endl;

		return;
	}

	sunSheProg.createProgram();
	sunSheProg.addShaderToProgram(vSunShader);
	sunSheProg.addShaderToProgram(fSunShader);
	vSunShader.deleteShader();
	fSunShader.deleteShader();

	if (!sunSheProg.linkProgram())
	{
		return;
	}


	// --- RING SHADER (letakkan DI SINI, sebelum generateBuffers) ---
	Shader vRing, fRing;
	vRing.loadShaderFromFile("..\\Shaders\\ring.vert", GL_VERTEX_SHADER);
	fRing.loadShaderFromFile("..\\Shaders\\ring.frag", GL_FRAGMENT_SHADER);

	if (!vRing.isShaderLoaded() || !fRing.isShaderLoaded()) {
		std::cerr << "ERROR::Ring shader failed to load." << std::endl;
	}
	else {
		ringShader.createProgram();
		ringShader.addShaderToProgram(vRing);
		ringShader.addShaderToProgram(fRing);
		vRing.deleteShader();
		fRing.deleteShader();

		if (!ringShader.linkProgram()) {
			std::cerr << "ERROR::Ring shader link failed." << std::endl;
		}
	}


	// Create Buffers
	sun.generateBuffers();
	mercury.generateBuffers();
	venus.generateBuffers();
	earth.generateBuffers();
	moon.generateBuffers();
	mars.generateBuffers();
	jupiter.generateBuffers();
	saturn.generateBuffers();
	uranus.generateBuffers();
	neptune.generateBuffers();
	skyBox.generateBuffers();
	saturnRing.generateBuffers();

	// Load textures
	sunTexture.fastLoad();
	mercuryTexture.fastLoad();
	venusTexture.fastLoad();
	earthTexture.fastLoad();
	moonTexture.fastLoad();
	marsTexture.fastLoad();
	jupiterTexture.fastLoad();
	saturnTexture.fastLoad();
	uranusTexture.fastLoad();
	neptuneTexture.fastLoad();
	skyBoxTexture.fastLoad();
	saturnRingTexture.fastLoad();
}

void OpenGLWindow::renderScene()
{
	// Check if any events have been activiated (key pressed, mouse moved etc.) and call corresponding response functions
	glfwPollEvents();
	doMovement();
	extern bool g_showWelcomeScreen;
	if (g_showWelcomeScreen)
	{
		showWelcomeScreen = true;
	}

	if (showWelcomeScreen && welcomeAlpha < 1.0f)
	{
		welcomeAlpha += deltaTime * 2.0f; // Fade in (0.5 detik)
		if (welcomeAlpha > 1.0f) welcomeAlpha = 1.0f;
	}
	else if (!showWelcomeScreen && welcomeAlpha > 0.0f)
	{
		welcomeAlpha -= deltaTime * 3.0f; // Fade out (0.3 detik)
		if (welcomeAlpha < 0.0f) welcomeAlpha = 0.0f;
	}
	showFPS();
	onWindowSizeChanged();

	// Clear the buffer
	glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// Camera positioning with manual rotation
	if (isPaused)
	{
		glm::vec3 targetPos;
		// Default distance (untuk planet seukuran Bumi) - SANGAT DEKAT
		float distance = 0.5f;

		switch (PlanetViewe)
		{
		case(Planets::Space): // Matahari
			targetPos = sun.getOrigin();
			distance = 5.0f; // Matahari tetap butuh jarak
			break;
		case(Planets::Mercury):
			targetPos = mercury.getOrigin();
			distance = 0.7f;  // Super dekat
			break;
		case(Planets::Venus):
			targetPos = venus.getOrigin();
			distance = 1.0f; // (pakai default)
			break;
		case(Planets::Earth):
			targetPos = earth.getOrigin();
			distance = 1.0f; // (pakai default)
			break;
		case(Planets::Moon):
			targetPos = moon.getOrigin();
			distance = 0.6f; // Paling dekat, fokus ke bulan
			break;
		case(Planets::Mars):
			targetPos = mars.getOrigin();
			distance = 0.8f; // Dekat
			break;
		case(Planets::Jupiter):
			targetPos = jupiter.getOrigin();
			distance = 1.5f; // Raksasa, masih butuh jarak
			break;
		case(Planets::Saturn):
			targetPos = saturn.getOrigin();
			distance = 1.8f; // Untuk melihat cincinnya
			break;
		case(Planets::Uranus):
			targetPos = uranus.getOrigin();
			distance = 1.0f;
			break;
		case(Planets::Neptune):
			targetPos = neptune.getOrigin();
			distance = 1.0f;
			break;
		default:
			targetPos = sun.getOrigin();
			distance = 2.0f;
			break;
		}

		float radianAngle = glm::radians(cameraAngle);
		float radianElev = glm::radians(cameraElevation);

		float x = targetPos.x + distance * cos(radianElev) * cos(radianAngle);
		float y = targetPos.y + distance * sin(radianElev);
		float z = targetPos.z + distance * cos(radianElev) * sin(radianAngle);

		camera.setPosition(glm::vec3(x, y, z));
		camera.lookAt(targetPos);
	}
	else
	{
		// Mode free camera (original) - JANGAN UBAH BLOK INI
		glm::vec3 offset = glm::vec3(1.0f, 1.0f, 1.0f);
		switch (PlanetViewe)
		{
		case(Planets::Mercury):
			camera.setPosition(mercury.getOrigin() + offset);
			break;
		case(Planets::Venus):
			camera.setPosition(venus.getOrigin() + offset);
			break;
			// ... (case lainnya biarkan seperti semula) ...
		case(Planets::Earth):
			camera.setPosition(earth.getOrigin() + offset);
			break;
		case(Planets::Moon):
			camera.setPosition(moon.getOrigin() + offset);
			break;
		case(Planets::Mars):
			camera.setPosition(mars.getOrigin() + offset);
			break;
		case(Planets::Jupiter):
			camera.setPosition(jupiter.getOrigin() + offset);
			break;
		case(Planets::Saturn):
			camera.setPosition(saturn.getOrigin() + offset);
			break;
		case(Planets::Uranus):
			camera.setPosition(uranus.getOrigin() + offset);
			break;
		case(Planets::Neptune):
			camera.setPosition(neptune.getOrigin() + offset);
			break;
		case(Planets::Space):
		default:
			break;
		}
	}

	sunSheProg.useProgram();
	GLint PVM_p = glGetUniformLocation(sunSheProg.getShaderProgramID(), "PVM");

	// SKY BOX
	glBindVertexArray(skyBox.getVAO());
	glm::mat4 PVM = getProjectionMatrix();
	glUniformMatrix4fv(PVM_p, 1, GL_FALSE, glm::value_ptr(PVM));
	skyBoxTexture.useTexture();
	skyBox.draw();
	glBindVertexArray(0);

	// SUN
	glBindVertexArray(sun.getVAO());
	if (!isPaused && welcomeAlpha < 0.5f) sun.addRotation();
	PVM = getProjectionMatrix() * camera.getViewMatrix() * sun.getModelMatrix();
	glUniformMatrix4fv(PVM_p, 1, GL_FALSE, glm::value_ptr(PVM));
	sunTexture.useTexture();
	sun.draw();
	glBindVertexArray(0);

	planetsSheProg.useProgram();
	GLint PV_p = glGetUniformLocation(planetsSheProg.getShaderProgramID(), "PV");
	GLint model_p = glGetUniformLocation(planetsSheProg.getShaderProgramID(), "model");

	// MERCURY
	glBindVertexArray(mercury.getVAO());
	if (!isPaused && welcomeAlpha < 0.5f) mercury.addRotation(2.5f, 0.8, 25);
	glm::mat4 PV = getProjectionMatrix() * camera.getViewMatrix();
	glUniformMatrix4fv(PV_p, 1, GL_FALSE, glm::value_ptr(PV));
	glUniformMatrix4fv(model_p, 1, GL_FALSE, glm::value_ptr(mercury.getModelMatrix()));
	mercuryTexture.useTexture();
	mercury.draw();
	glBindVertexArray(0);

	// VENUS
	glBindVertexArray(venus.getVAO());
	if (!isPaused && welcomeAlpha < 0.5f) venus.addRotation(3.5f, 0.9, 28);
	PV = getProjectionMatrix() * camera.getViewMatrix();
	glUniformMatrix4fv(PV_p, 1, GL_FALSE, glm::value_ptr(PV));
	glUniformMatrix4fv(model_p, 1, GL_FALSE, glm::value_ptr(venus.getModelMatrix()));
	venusTexture.useTexture();
	venus.draw();
	glBindVertexArray(0);

	// EARTH
	glBindVertexArray(earth.getVAO());
	if (!isPaused && welcomeAlpha < 0.5f) earth.addRotation(4.5f, 0.8, 30);
	PV = getProjectionMatrix() * camera.getViewMatrix();
	glUniformMatrix4fv(PV_p, 1, GL_FALSE, glm::value_ptr(PV));
	glUniformMatrix4fv(model_p, 1, GL_FALSE, glm::value_ptr(earth.getModelMatrix()));
	earthTexture.useTexture();
	earth.draw();
	glBindVertexArray(0);

	// MOON
	glBindVertexArray(moon.getVAO());
	if (!isPaused && welcomeAlpha < 0.5f) moon.addRotation(0.5f, 4, 30, earth.getOrigin());
	PV = getProjectionMatrix() * camera.getViewMatrix();
	glUniformMatrix4fv(PV_p, 1, GL_FALSE, glm::value_ptr(PV));
	glUniformMatrix4fv(model_p, 1, GL_FALSE, glm::value_ptr(moon.getModelMatrix()));
	moonTexture.useTexture();
	moon.draw();
	glBindVertexArray(0);

	// MARS
	glBindVertexArray(mars.getVAO());
	if (!isPaused && welcomeAlpha < 0.5f) mars.addRotation(5.5f, 0.7, 34);
	PV = getProjectionMatrix() * camera.getViewMatrix();
	glUniformMatrix4fv(PV_p, 1, GL_FALSE, glm::value_ptr(PV));
	glUniformMatrix4fv(model_p, 1, GL_FALSE, glm::value_ptr(mars.getModelMatrix()));
	marsTexture.useTexture();
	mars.draw();
	glBindVertexArray(0);

	// JUPITER
	glBindVertexArray(jupiter.getVAO());
	if (!isPaused && welcomeAlpha < 0.5f) jupiter.addRotation(7.0f, 0.6, 40);
	PV = getProjectionMatrix() * camera.getViewMatrix();
	glUniformMatrix4fv(PV_p, 1, GL_FALSE, glm::value_ptr(PV));
	glUniformMatrix4fv(model_p, 1, GL_FALSE, glm::value_ptr(jupiter.getModelMatrix()));
	jupiterTexture.useTexture();
	jupiter.draw();
	glBindVertexArray(0);

	// SATURN
	glBindVertexArray(saturn.getVAO());
	if (!isPaused && welcomeAlpha < 0.5f) saturn.addRotation(8.5f, 0.5, 35);
	PV = getProjectionMatrix() * camera.getViewMatrix();
	glUniformMatrix4fv(PV_p, 1, GL_FALSE, glm::value_ptr(PV));
	glUniformMatrix4fv(model_p, 1, GL_FALSE, glm::value_ptr(saturn.getModelMatrix()));
	saturnTexture.useTexture();
	saturn.draw();
	glBindVertexArray(0);
	// ============ SATURN RING (TILT ASLI SATURN) ============
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glBindVertexArray(saturnRing.getVAO());

	glm::mat4 ringModel = saturn.getModelMatrix();
	ringModel = glm::rotate(ringModel, glm::radians(26.73f), glm::vec3(1, 0, 0));

	glUniformMatrix4fv(model_p, 1, GL_FALSE, glm::value_ptr(ringModel));
	saturnRingTexture.useTexture();
	saturnRing.draw();
	glBindVertexArray(0);

	glDisable(GL_BLEND);
	// ============ END SATURN RING ============


	// URANUS
	glBindVertexArray(uranus.getVAO());
	if (!isPaused && welcomeAlpha < 0.5f) uranus.addRotation(9.5f, 0.7, 40);
	PV = getProjectionMatrix() * camera.getViewMatrix();
	glUniformMatrix4fv(PV_p, 1, GL_FALSE, glm::value_ptr(PV));
	glUniformMatrix4fv(model_p, 1, GL_FALSE, glm::value_ptr(uranus.getModelMatrix()));
	uranusTexture.useTexture();
	uranus.draw();
	glBindVertexArray(0);

	// NEPTUNE
	glBindVertexArray(neptune.getVAO());
	if (!isPaused && welcomeAlpha < 0.5f) neptune.addRotation(10.0f, 0.85f, 40);
	PV = getProjectionMatrix() * camera.getViewMatrix();
	glUniformMatrix4fv(PV_p, 1, GL_FALSE, glm::value_ptr(PV));
	glUniformMatrix4fv(model_p, 1, GL_FALSE, glm::value_ptr(neptune.getModelMatrix()));
	neptuneTexture.useTexture();
	neptune.draw();
	glBindVertexArray(0);

	// ============ IMGUI RENDERING ============
// Start the Dear ImGui frame
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();

	// ============ WELCOME SCREEN ============
	if (welcomeAlpha > 0.01f)
	{
		// Semi-transparent overlay (push/pop seimbang)
		ImGui::SetNextWindowPos(ImVec2(0, 0));
		ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
		ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.0f, 0.0f, 0.0f, 0.5f * welcomeAlpha));
		ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
		ImGui::Begin("WelcomeOverlay", nullptr,
			ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
			ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar);
		ImGui::End();
		ImGui::PopStyleVar();               // pop WindowBorderSize
		ImGui::PopStyleColor();             // pop WindowBg

		// Welcome window
		ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x * 0.5f, ImGui::GetIO().DisplaySize.y * 0.5f),
			ImGuiCond_Always, ImVec2(0.5f, 0.5f));
		ImGui::SetNextWindowSize(ImVec2(600, 0), ImGuiCond_Always); // tinggi auto

		ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.1f, 0.1f, 0.15f, 0.95f * welcomeAlpha));
		ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.3f, 0.5f, 0.8f, welcomeAlpha));
		ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 2.0f);
		ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 10.0f);

		ImGui::Begin("Welcome", nullptr,
			ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
			ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);

		// Main text color (push -> pop)
		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, welcomeAlpha));

		// Title (use a temporary color then pop)
		// =================== TITLE ======================
		ImGui::Spacing();
		ImGui::Spacing();

		// Garis atas
		DrawCenteredLine(welcomeAlpha);

		// Judul utama
		{
			const char* title = "WELCOME TO EDUSOLAR";
			ImVec2 textSize = ImGui::CalcTextSize(title);
			float center = (ImGui::GetWindowSize().x - textSize.x) * 0.5f;

			ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.3f, 0.7f, 1.0f, welcomeAlpha));
			ImGui::SetCursorPosX(center);
			ImGui::Text("%s", title);
			ImGui::PopStyleColor();
		}

		// Garis bawah
		DrawCenteredLine(welcomeAlpha);

		ImGui::Spacing();
		ImGui::Spacing();


		// Subtitle
		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.8f, 0.8f, 0.8f, welcomeAlpha));
		ImGui::SetCursorPosX((ImGui::GetWindowSize().x - ImGui::CalcTextSize("Selamat Menjelajahi Tata Surya!").x) * 0.5f);
		ImGui::Text("Selamat Menjelajahi Tata Surya!");
		ImGui::PopStyleColor(); // pop subtitle color

		ImGui::Spacing(); ImGui::Spacing();
		ImGui::Separator();
		ImGui::Spacing(); ImGui::Spacing();

		// ================= DESKRIPSI EDUKATIF (RAPIH) =================
		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.95f, 0.95f, 0.95f, welcomeAlpha));
		ImGui::Spacing();
		//ImGui::SeparatorText("");
		ImGui::PushTextWrapPos(ImGui::GetContentRegionAvail().x);

		ImGui::TextWrapped(
			"Edusolar adalah aplikasi pembelajaran interaktif yang membantu kamu memahami tata surya dengan cara yang seru dan mudah. "
			"Di sini, kamu bisa menjelajahi planet-planet, melihat orbitnya, hingga belajar karakteristik unik tiap planet secara visual. "
			"Semua dibuat agar kamu bisa belajar sambil bermain,selamat belajar!!"
		);

		ImGui::PopTextWrapPos();
		ImGui::PopStyleColor(); // pop deskripsi text color

		ImGui::Spacing(); ImGui::Spacing();
		ImGui::Separator();
		ImGui::Spacing(); ImGui::Spacing();

		// Controls
		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.9f, 0.3f, welcomeAlpha));
		ImGui::Text("Petunjuk Aplikasi:");
		ImGui::PopStyleColor();

		ImGui::Spacing();

		ImGui::BulletText("1-9 : Fokus & informasi planet");
		ImGui::BulletText("M   : Fokus ke Matahari");
		ImGui::BulletText("Arrow Keys : Rotasi kamera di sekitar planet");
		ImGui::BulletText("0 : Mode kamera bebas");
		ImGui::BulletText("WASD : Gerakan kamera (mode bebas)");
		ImGui::BulletText("Mouse : Melihat sekitar");

		ImGui::Spacing(); ImGui::Spacing();
		ImGui::Separator();
		ImGui::Spacing(); ImGui::Spacing();

		// Press ENTER (blink)
		{
			float blinkAlpha = (sin(glfwGetTime() * 3.0f) * 0.5f + 0.5f) * welcomeAlpha;
			ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.3f, 1.0f, 0.3f, blinkAlpha));
			ImGui::SetCursorPosX((ImGui::GetWindowSize().x - ImGui::CalcTextSize("[Tekan ENTER untuk memulai]").x) * 0.5f);
			ImGui::Text("[Tekan ENTER untuk memulai]");
			ImGui::PopStyleColor();
		}

		ImGui::Spacing();

		// Footer
		//ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.5f, 0.5f, 0.5f, welcomeAlpha * 0.7f));
		//ImGui::SetCursorPosX((ImGui::GetWindowSize().x - ImGui::CalcTextSize("Dibuat dengan OpenGL & ImGui").x) * 0.5f);
		//ImGui::Text("Dibuat dengan OpenGL & ImGui");
		//ImGui::PopStyleColor();

		ImGui::PopStyleColor(); // pop main text color
		ImGui::End();

		ImGui::PopStyleVar(); // pop WindowRounding
		ImGui::PopStyleVar(); // pop WindowBorderSize
		ImGui::PopStyleColor(); // pop Border color
		ImGui::PopStyleColor(); // pop WindowBg color
	}
	// ============ END WELCOME SCREEN ============



	// Show planet info if triggered
	if (showPlanetInfo && planetDB.find(selectedPlanet) != planetDB.end())
	{
		PlanetData& planet = planetDB[selectedPlanet];

		ImGui::SetNextWindowSize(ImVec2(600, 500), ImGuiCond_FirstUseEver);
		ImGui::SetNextWindowPos(ImVec2(100, 50), ImGuiCond_FirstUseEver);

		ImGui::Begin(planet.name.c_str(), &showPlanetInfo, ImGuiWindowFlags_NoCollapse);

		// Header
		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.8f, 0.2f, 1.0f));
		ImGui::Text("=== INFORMASI PLANET ===");
		ImGui::PopStyleColor();
		ImGui::Separator();
		ImGui::Spacing();

		// Data planet
		ImGui::BulletText("Diameter: %s", planet.diameter.c_str());
		ImGui::BulletText("Massa: %s", planet.mass.c_str());
		ImGui::BulletText("Jarak dari Matahari: %s", planet.distanceFromSun.c_str());
		ImGui::BulletText("Rotasi (1 hari): %s", planet.rotationPeriod.c_str());
		ImGui::BulletText("Revolusi (1 tahun): %s", planet.revolutionPeriod.c_str());
		ImGui::BulletText("Suhu Permukaan: %s", planet.surfaceTemp.c_str());

		ImGui::Spacing();
		ImGui::Separator();
		ImGui::Spacing();

		// Karakteristik
		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.5f, 1.0f, 0.5f, 1.0f));
		ImGui::Text("KARAKTERISTIK:");
		ImGui::PopStyleColor();
		ImGui::TextWrapped("%s", planet.characteristics.c_str());

		ImGui::Spacing();
		ImGui::Separator();
		ImGui::Spacing();

		// Fun Fact
		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.5f, 0.8f, 1.0f));
		ImGui::Text("FUN FACT:");
		ImGui::PopStyleColor();
		ImGui::TextWrapped("%s", planet.funFact.c_str());

		ImGui::Spacing();
		ImGui::Separator();
		ImGui::Spacing();

		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.7f, 0.7f, 0.7f, 1.0f));
		ImGui::Text("Tekan ESC atau klik [X] untuk menutup");
		ImGui::PopStyleColor();

		ImGui::End();
	}

	// Rendering
	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
	// ============ END IMGUI RENDERING ============

	// Swap the screen buffers
	glfwSwapBuffers(this->window);
}

void OpenGLWindow::runApp()
{
	initializeScene();
	// Background sound
	//audiere::AudioDevicePtr device = audiere::OpenDevice();
	//audiere::OutputStreamPtr sound(OpenSound(device, "..\\sounds\\space.wav", false));
	//sound->play();
	//sound->setRepeat(true);
	//sound->setVolume(1.0f);

	// Set window icon
	GLFWimage icons[1];
	icons[0].pixels = SOIL_load_image("..\\textures\\logo.jpg", &icons[0].width, &icons[0].height, 0, SOIL_LOAD_RGBA);
	glfwSetWindowIcon(window, 1, icons);
	SOIL_free_image_data(icons[0].pixels);

	//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	// Game loop
	while (!glfwWindowShouldClose(this->window))
	{
		GLfloat currentFrame = glfwGetTime();
		deltaTime = currentFrame - previousFrame;
		previousFrame = currentFrame;
		renderScene();
	}

}

OpenGLWindow::~OpenGLWindow()
{
	// Cleanup ImGui
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();

	// Terminate GLFW, clearing any resources allocated by GLFW.
	glfwTerminate();
}

void OpenGLWindow::mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
	// Tambahkan ini di awal function:
	extern bool g_showPlanetInfo;
	if (g_showPlanetInfo) return; // Disable mouse saat lihat info planet

	if (firstMouse)
	{
		lastX = xpos;
		lastY = ypos;
		firstMouse = false;	
	}

	GLfloat xoffset = xpos - lastX;
	GLfloat yoffset = lastY - ypos;

	lastX = xpos;
	lastY = ypos;

	camera.processMouseMovement(xoffset, yoffset);
}

void OpenGLWindow::scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
	camera.processMouseScroll(yoffset);
}