#include <iostream>
#include <cmath>

// GLEW
#include <GL/glew.h>

// GLFW
#include <GLFW/glfw3.h>

// Other Libs
#include "stb_image.h"

// GLM Mathematics
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

//Load Models
#include "SOIL2/SOIL2.h"


// Other includes
#include "Shader.h"
#include "Camera.h"
#include "Model.h"

// Function prototypes
void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode);
void MouseCallback(GLFWwindow* window, double xPos, double yPos);
void DoMovement();

// Window dimensions
const GLuint WIDTH = 1920, HEIGHT = 1080;
int SCREEN_WIDTH, SCREEN_HEIGHT;

// Camera
Camera  camera(glm::vec3(0.0f, 0.0f, 3.0f));
GLfloat lastX = WIDTH / 2.0;
GLfloat lastY = HEIGHT / 2.0;
bool keys[1024];
bool firstMouse = true;
// Light attributes
glm::vec3 lightPos(0.0f, 0.0f, 0.0f);
glm::vec3 SpotlightPos(0.0f, 0.0f, 0.0f);
glm::vec3 SpotlightDir(0.0f, 0.0f, 0.0f);


//genera la documentacion para cada variable
bool activeuno = false;//activa la animacion de los cajones
bool activepantalla = false;//activa la animaciom de prender la patanlla de la computadora 
bool activeespejo = false;//Activa la animacion de romper el espejo
bool animhoja = false;//activa la animacion de la hoja de la impresora
bool impresion2 = false;//activa el segungo recorrido de la hoja
bool impresion4 = false;//activa la caida de la hoja
bool nave1 = false;

glm::vec3 spotlightColor = glm::vec3(0.0f, 0.0f, 0.0f);//spotlight color dentro del monitor de la computadora
float fisuraespejo = 0.0f;//controla la distancia de la fisura del espejo
float animcajones = 0.0f;//controla la distancia de los cajones
float tiempo2 = 0.0f;//es el tiempo que se le envia al shader en la caida de la
float tiempo = 0.0f;//es el la posicion en x de la nave
float speed = 0.0f;//controla la velocidad de la nave
float speed2 = 0.0f;//controla el valocidad de caide la hoja

float impresion = 0.0f;//controla la distancia de cada fragmento de la hoja al ser succionada
float impresion3 = 0.0f;//controla la distania la hoja al caer al suelo
float pendiente = 0.24f * -1;//controla la pendiente de la hoja al ser succionada
glm::mat4 modelTemp = glm::mat4(1.0f);//guarda la posicon de la hoja al ser impresa


float x = 0;//posicion en x de la nave
float y = 0.0f;//posicion en y de la nave
float z = 0.0f;	//posicion en z de la nave
float derivada = 0.0f;//guarda la derivada de la posicion de la nave
float inclinacion = 0.0f;//guarda la inclinacion de la nave


// Positions of the point lights
glm::vec3 pointLightPositions[] = {
	glm::vec3(-1.185f,1.54f, -11.444f),
	glm::vec3(4.0f,1.0f, 4.0f),
	glm::vec3(-4.0f,1.0f, 4.0f),
	glm::vec3(-4.0f,1.0f, -4.0f)
};

float vertices[] = {
	 -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
		0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
		0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
		0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
	   -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
	   -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,

	   -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
		0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
		0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
		0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
	   -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
	   -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,

	   -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
	   -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
	   -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
	   -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
	   -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
	   -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,

		0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
		0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
		0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
		0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
		0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
		0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,

	   -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
		0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
		0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
		0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
	   -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
	   -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,

	   -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
		0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
		0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
		0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
	   -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
	   -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f
};


// Deltatime
GLfloat deltaTime = 0.0f;	// Time between current frame and last frame
GLfloat lastFrame = 0.0f;  	// Time of last frame

int main()
{

	// Init GLFW
	glfwInit();

	// Create a GLFWwindow object that we can use for GLFW's functions
	GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Iluminacion 2", nullptr, nullptr);

	if (nullptr == window)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();

		return EXIT_FAILURE;
	}

	glfwMakeContextCurrent(window);

	glfwGetFramebufferSize(window, &SCREEN_WIDTH, &SCREEN_HEIGHT);

	// Set the required callback functions
	glfwSetKeyCallback(window, KeyCallback);
	glfwSetCursorPosCallback(window, MouseCallback);

	// Set this to true so GLEW knows to use a modern approach to retrieving function pointers and extensions
	glewExperimental = GL_TRUE;//esta es varible global
	// Initialize GLEW to setup the OpenGL Function pointers
	if (GLEW_OK != glewInit())
	{
		std::cout << "Failed to initialize GLEW" << std::endl;
		return EXIT_FAILURE;
	}

	// Define the viewport dimensions
	glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);



	Shader lightingShader("Shaders/lighting.vs", "Shaders/lighting.frag");
	Shader lampShader("Shaders/lamp.vs", "Shaders/lamp.frag");
	Shader Anim2("Shaders/anim2.vs", "Shaders/anim2.frag");

	Model nave((char*)"prueba/nave2.obj");
	Model casa((char*)"prueba/CASA.obj");
	Model cajon((char*)"prueba/CAJON.obj");
	Model ropero((char*)"prueba/ropero.obj");
	Model compu((char*)"prueba/computadora.obj");
	Model tabla((char*)"prueba/tablaperiodica.obj");
	Model impresora((char*)"prueba/impresora.obj");
	Model hoja1((char*)"prueba/hoja1.obj");
	Model hoja2((char*)"prueba/hoja2.obj");
	Model hoja3((char*)"prueba/hoja3.obj");
	Model hoja4((char*)"prueba/hoja4.obj");
	Model hoja5((char*)"prueba/hoja5.obj");
	Model hojacompletada((char*)"prueba/hojaimpresora.obj");
	Model pantalla((char*)"prueba/pantallacomputadora.obj");
	Model pantallanegra((char*)"prueba/pantallanegra.obj");
	Model espejoarriba((char*)"prueba/espejoarriba.obj");
	Model espejoabajoizquiera((char*)"prueba/espejoabajoizquiera.obj");
	Model espejoabajoderecha((char*)"prueba/espejoabajoderecha.obj");
	Model cajonesmesa((char*)"prueba/cajonesmesa.obj");
	Model aersol((char*)"prueba/aerosol.obj");
	Model armario((char*)"prueba/puertarmario.obj");
	Model perillas((char*)"prueba/perillas.obj");
	Model ventana((char*)"prueba/ventana.obj");
	Model ventana2((char*)"prueba/ventana2.obj");
	Model tablaperiodica((char*)"prueba/tablaperiodica.obj");
	Model lampara((char*)"prueba/lampara.obj");
	Model mesa((char*)"prueba/mesa.obj");
	Model vidriotele ((char*)"prueba/vidriotele.obj");
	Model tele((char*)"prueba/tele.obj");
	Model mueblemesa ((char*)"prueba/mueblemesa.obj");
	Model sillas((char*)"prueba/sillas.obj");
	Model sofa((char*)"prueba/sofa.obj");
	Model chimenea((char*)"prueba/chimenea.obj");
	Model tetera((char*)"prueba/tetera.obj");


	// First, set the container's VAO (and VBO)
	GLuint VBO, VAO;//es una variable global
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	// Position attribute
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (GLvoid*)0);
	glEnableVertexAttribArray(0);
	// normal attribute
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	// Set texture units
	lightingShader.Use();

	glm::mat4 projection = glm::perspective(camera.GetZoom(), (GLfloat)SCREEN_WIDTH / (GLfloat)SCREEN_HEIGHT, 0.1f, 100.0f);



	// Game loop
	while (!glfwWindowShouldClose(window))
	{

		// Calculate deltatime of current frame
		GLfloat currentFrame = glfwGetTime();
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;

		// Check if any events have been activiated (key pressed, mouse moved etc.) and call corresponding response functions
		glfwPollEvents();
		DoMovement();

		// Clear the colorbuffer
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// OpenGL options
		glEnable(GL_DEPTH_TEST);


		// Use cooresponding shader when setting uniforms/drawing objects
		lightingShader.Use();
		glUniform1i(glGetUniformLocation(lightingShader.Program, "material.diffuse"), 0);
		glUniform1i(glGetUniformLocation(lightingShader.Program, "material.specular"), 1);

		GLint viewPosLoc = glGetUniformLocation(lightingShader.Program, "viewPos");
		glUniform3f(viewPosLoc, camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);


		// Directional light
		glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.direction"), -0.2f, -1.0f, -0.3f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.ambient"), 0.6f, 0.6f, 0.6f);//es para el escenario
		glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.diffuse"), 0.6f, 0.6f, 0.6f);//es para el escenario
		glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.specular"), 0.1f, 0.1f, 0.1f);




		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[0].position"), pointLightPositions[0].x, pointLightPositions[0].y, pointLightPositions[0].z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[0].ambient"), 0.0f, 0.0f, 0.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[0].diffuse"), 0.0f, 0.0f, 0.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[0].specular"), 0.0f, 0.0f, 0.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[0].constant"), 1.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[0].linear"), 0.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[0].quadratic"), 0.0f);



		// Point light 2
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[1].position"), pointLightPositions[1].x, pointLightPositions[1].y, pointLightPositions[1].z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[1].ambient"), 0.0f, 0.0f, 0.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[1].diffuse"), 0.0f, 0.0f, 0.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[1].specular"), 0.0f, 0.0f, 0.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[1].constant"), 1.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[1].linear"), 0.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[1].quadratic"), 0.0f);


		// Point light 3
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[2].position"), pointLightPositions[2].x, pointLightPositions[2].y, pointLightPositions[2].z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[2].ambient"), 0.0f, 0.0f, 0.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[2].diffuse"), 0.0f, 0.0f, 0.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[2].specular"), 0.0f, 0.0f, 0.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[2].constant"), 1.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[2].linear"), 0.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[2].quadratic"), 0.0f);

		// Point light 4
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[3].position"), pointLightPositions[3].x, pointLightPositions[3].y, pointLightPositions[3].z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[3].ambient"), 0.0f, 0.0f, 0.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[3].diffuse"), 0.0f, 0.0f, 0.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[3].specular"), 0.0f, 0.0f, 0.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[3].constant"), 1.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[3].linear"), 0.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[3].quadratic"), 0.0f);

		// SpotLight
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.position"), -5.420029, 5.460031, -11.280163);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.direction"), -0.140000, 0.1, 5.040020);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.ambient"), spotlightColor.x, spotlightColor.y, spotlightColor.z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.diffuse"), spotlightColor.x, spotlightColor.y, spotlightColor.z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.specular"), 0.2f, 0.2f, 0.2f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.constant"), 1.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.linear"), 1.8f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.quadratic"), 2.2f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.cutOff"), glm::cos(glm::radians(28.0f)));//cono interno
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.outerCutOff"), glm::cos(glm::radians(30.0f)));//cono externo


		// Set material properties
		glUniform1f(glGetUniformLocation(lightingShader.Program, "material.shininess"), 10.0f);

		// Create camera transformations
		glm::mat4 view;//esto es varible
		view = camera.GetViewMatrix();
		// Get the uniform locations

		GLint modelLoc = glGetUniformLocation(lightingShader.Program, "model");
		GLint viewLoc = glGetUniformLocation(lightingShader.Program, "view");
		GLint projLoc = glGetUniformLocation(lightingShader.Program, "projection");

		// Pass the matrices to the shader
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
		glm::mat4 model(1);

		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		casa.Draw(lightingShader);
		model = glm::mat4(1);


		model = glm::mat4(1);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		cajon.Draw(lightingShader);

		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(0.0f, 0.0f, animcajones));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		cajonesmesa.Draw(lightingShader);

		model = glm::mat4(1);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		ropero.Draw(lightingShader);

		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(0.0f, fisuraespejo, 0.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		espejoarriba.Draw(lightingShader);

		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(0.0f, 0.0f, fisuraespejo));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		espejoabajoderecha.Draw(lightingShader);

		model = glm::mat4(1);
		model = glm::translate(model, glm::vec3(0.0f, 0.0f, -fisuraespejo));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		espejoabajoizquiera.Draw(lightingShader);


		model = glm::mat4(1);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		compu.Draw(lightingShader);

		model = glm::mat4(1);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		aersol.Draw(lightingShader);

		model = glm::mat4(1);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		armario.Draw(lightingShader);

		model = glm::mat4(1);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		perillas.Draw(lightingShader);

		model = glm::mat4(1);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		impresora.Draw(lightingShader);

		model = glm::mat4(1);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		ventana2.Draw(lightingShader);

		model = glm::mat4(1);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		mesa.Draw(lightingShader);

		model = glm::mat4(1);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		tele.Draw(lightingShader);

		model = glm::mat4(1);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		mueblemesa.Draw(lightingShader);

		model = glm::mat4(1);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		sillas.Draw(lightingShader);

		model = glm::mat4(1);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		sofa.Draw(lightingShader);
		
		model = glm::mat4(1);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		chimenea.Draw(lightingShader);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "material.shininess"), 90.0f);
		model = glm::mat4(1);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		tetera.Draw(lightingShader);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "material.shininess"), 10.0f);
		model = glm::mat4(1);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		tablaperiodica.Draw(lightingShader);

		glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.specular"), 0.35f, 0.35f, 0.38f);
		model = glm::mat4(1);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		lampara.Draw(lightingShader);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.specular"), 0.1f, 0.1f, 0.1f);
		
		model = glm::mat4(1);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
		if (activepantalla)
			pantalla.Draw(lightingShader);
		else
			pantallanegra.Draw(lightingShader);

		model = glm::mat4(1);


		if (nave1) {

			tiempo = speed2;
			x = 0.0f;
			if (y > -0.64) {
				y = 0.0294 * pow(tiempo, 5) - 0.2270 * pow(tiempo, 4) + 0.4523 * pow(tiempo, 3)
					- 0.3438 * pow(tiempo, 2) + 0.9120 * tiempo + 0.0015;
				z = tiempo;
			}
			derivada = (1470 * pow(tiempo, 4) - 9080 * pow(tiempo, 3) + 13569 * pow(tiempo, 2)
				- 6876 * tiempo + 9120) / 10000.0f;
			inclinacion = atan(derivada);
			model = glm::mat4(1);
			model = glm::translate(model, glm::vec3(-5.977, 5.2, -10.933));

			model = glm::translate(model, glm::vec3(x, y, z));
			model = glm::rotate(model, inclinacion, glm::vec3(1.0f, 0.0, 0.0f));
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
			glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
			nave.Draw(lightingShader);
			model = glm::mat4(1);

		}
		else {
			model = glm::mat4(1);
			x = 0.0f;
			y = 0.0f;
			z = 0.0f;
			model = glm::translate(model, glm::vec3(-5.977, 5.2, -10.933));
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
			glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
			nave.Draw(lightingShader);

		}
		model = glm::mat4(1);
		if (animhoja) {
			model = glm::mat4(1);
			model = glm::translate(model, glm::vec3(0, (pendiente * impresion), -impresion));
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
			glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
			if (impresion < 0.031f)
				hoja1.Draw(lightingShader);
			model = glm::mat4(1);
			model = glm::translate(model, glm::vec3(0, (pendiente * impresion), -impresion));
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
			glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
			if (impresion < 0.059f)
				hoja2.Draw(lightingShader);
			model = glm::mat4(1);
			model = glm::translate(model, glm::vec3(0, (pendiente * impresion), -impresion));
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
			glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
			if (impresion < 0.085f)
				hoja3.Draw(lightingShader);
			model = glm::mat4(1);
			model = glm::translate(model, glm::vec3(0, (pendiente * impresion), -impresion));
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
			glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
			if (impresion < 0.115f)
				hoja4.Draw(lightingShader);
			model = glm::mat4(1);
			model = glm::translate(model, glm::vec3(0, (pendiente * impresion), -impresion));
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
			glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
			if (impresion < 0.145f)
				hoja5.Draw(lightingShader);
			if (impresion2) {
				model = glm::mat4(1);
				modelTemp = model = glm::translate(model, glm::vec3(0, 0, impresion3));
				glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
				glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
				hojacompletada.Draw(lightingShader);

			}

		}
		else {
			impresion = 0.0f;
			impresion2 = false;
			impresion3 = 0.0f;
			impresion4 = false;
			speed = 0.0f;

			model = glm::mat4(1);
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
			glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
			hoja1.Draw(lightingShader);
			model = glm::mat4(1);
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
			glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
			hoja2.Draw(lightingShader);
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
			glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
			hoja3.Draw(lightingShader);
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
			glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
			hoja4.Draw(lightingShader);
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
			glUniform1i(glGetUniformLocation(lightingShader.Program, "activeTransparency"), 0.0);
			hoja5.Draw(lightingShader);

		}
		glBindVertexArray(0);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);//como son los pixeles, opacos, transparentes, etc
		model = glm::mat4(1);

		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform4f(glGetUniformLocation(lightingShader.Program, "colorAlpha"), 1.0, 1.0f, 1.0f, 0.75);
		ventana.Draw(lightingShader);
		model = glm::mat4(1);
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform4f(glGetUniformLocation(lightingShader.Program, "colorAlpha"), 1.0, 1.0f, 1.0f, 0.20);
		vidriotele.Draw(lightingShader);

		glDisable(GL_BLEND);
		glUniform4f(glGetUniformLocation(lightingShader.Program, "colorAlpha"), 1.0, 1.0f, 1.0f, 1.0);

		//Desactiva el canal alfa 
		glBindVertexArray(0);

		Anim2.Use(); //Anima el salvavidas
		modelLoc = glGetUniformLocation(Anim2.Program, "model");
		viewLoc = glGetUniformLocation(Anim2.Program, "view");
		projLoc = glGetUniformLocation(Anim2.Program, "projection");
		// Set matrices
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		model = glm::mat4(1);

		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		if (impresion4) {
			tiempo2 = speed;
			model = modelTemp;
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
			glUniform1f(glGetUniformLocation(Anim2.Program, "time"), tiempo2);
			hojacompletada.Draw(Anim2);
		}
		glBindVertexArray(0);

		// Swap the screen buffers
		glfwSwapBuffers(window);
	}


	// Terminate GLFW, clearing any resources allocated by GLFW.
	glfwTerminate();



	return 0;
}

// Moves/alters the camera positions based on user input
void DoMovement()
{

	// Camera controls
	if (keys[GLFW_KEY_W] || keys[GLFW_KEY_UP])
	{
		camera.ProcessKeyboard(FORWARD, deltaTime);

	}

	if (keys[GLFW_KEY_S] || keys[GLFW_KEY_DOWN])
	{
		camera.ProcessKeyboard(BACKWARD, deltaTime);


	}

	if (keys[GLFW_KEY_A] || keys[GLFW_KEY_LEFT])
	{
		camera.ProcessKeyboard(LEFT, deltaTime);


	}

	if (keys[GLFW_KEY_D] || keys[GLFW_KEY_RIGHT])
	{
		camera.ProcessKeyboard(RIGHT, deltaTime);


	}
	if (activeuno == true) {
		if (animcajones < 0.4)
			animcajones += 0.01f*(glfwGetTime()*0.01);
	}
	if (activeuno == false) {
		if (animcajones > 0.0)
			animcajones -= 0.01f * (glfwGetTime() * 0.01);


	}
	if (animhoja == true) {
		if (impresion < 0.200) {
			impresion += 0.001f * (glfwGetTime() * 0.01);
		}
		else
			impresion2 = true;


	}
	if (impresion2) {
		if (impresion3 < 0.139)
			impresion3 += 0.001f * (glfwGetTime() * 0.01);
		else {
			impresion4 = true;
			impresion2 = false;
		}


	}
	if (impresion4) {
		if (speed < 5.9) {
			speed += 0.01f * (glfwGetTime() * 0.01);

		}
	}
	if (animhoja == false) {
		speed = 0.0f;
	}

	if (nave1 == true) {
		if (speed2 < 4.11) {
			speed2 += 0.01f * (glfwGetTime() * 0.01);

		}

	}
	if (nave1 == false) {
		speed2 = 0.0f;
	}

}

// Is called whenever a key is pressed/released via GLFW
void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode)
{
	if (GLFW_KEY_ESCAPE == key && GLFW_PRESS == action)
	{
		glfwSetWindowShouldClose(window, GL_TRUE);
	}

	if (key >= 0 && key < 1024)
	{
		if (action == GLFW_PRESS)
		{
			keys[key] = true;
		}
		else if (action == GLFW_RELEASE)
		{
			keys[key] = false;
		}
	}
	if (keys[GLFW_KEY_KP_1]) {
		if (activeuno == false)
			activeuno = true;
		else
			activeuno = false;
	}
	if (keys[GLFW_KEY_KP_0])
	{
		if (activepantalla == false) {
			activepantalla = true;
			spotlightColor = glm::vec3(0.2f, 0.2f, 0.2f);
		}
		else {
			activepantalla = false;
			spotlightColor = glm::vec3(0.0f, 0.0f, 0.0f);
		}
	}
	if (keys[GLFW_KEY_KP_3])
	{
		if (activeespejo == false) {
			activeespejo = true;
			fisuraespejo = 0.01f;
		}
		else {
			activeespejo = false;
			fisuraespejo = 0.0f;
		}
	}
	if (keys[GLFW_KEY_KP_5]) {
		if (animhoja == false) {
			animhoja = true;

		}
		else {
			animhoja = false;
		}

	}
	if (keys[GLFW_KEY_5]) {
		if (nave1 == false) {
			nave1 = true;

		}
		else {
			nave1 = false;

		}
	}


}

void MouseCallback(GLFWwindow* window, double xPos, double yPos)
{
	if (firstMouse)
	{
		lastX = xPos;
		lastY = yPos;
		firstMouse = false;
	}

	GLfloat xOffset = xPos - lastX;
	GLfloat yOffset = lastY - yPos;  // Reversed since y-coordinates go from bottom to left

	lastX = xPos;
	lastY = yPos;

	camera.ProcessMouseMovement(xOffset, yOffset);
}