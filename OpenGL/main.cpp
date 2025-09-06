#include<iostream>
#include <SDL.h>
#include <glad/glad.h> // Include GLAD header
#include <vector>
#include <string>
#include<fstream>
#define GLM_FORCE_SWIZZLE

// Include all GLM core / GLSL features
#include <glm/glm.hpp> // vec2, vec3, mat4, radians
// Include all GLM extensions
#include <glm/ext.hpp> // perspective, translate, rotate
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

#include"Camera.hpp"

SDL_Event e;


using namespace std;
void GlmBegginer() {
	// Create a 'vertex' i.e point This is the local coordinates
	// 1.0f at the end is the 'w' coordinate
	// w = 1 means we have a position
	glm::vec4 vertex(1.0f, 5.0f, 1.0f, 1.0f);
	
	// Create a model matrix for our geometry
	// Initilize with '1' for identity matrix
	// Note: Do not count on GLM to provide you an identity matrix
	glm::mat4 model(1.0f);

	// perform some transformations (i.e moving us in the world)
	// we are now in 'world space'

	// Scaling Matrix
	glm::mat4 s = glm::scale(glm::mat4(1.0f), glm::vec3(2.0f, 2.0f, 2.0f));

	// Rotation matrix
	glm::mat4 r = glm::rotate(glm::mat4(1.0f), glm::radians(180.0f), glm::vec3(0, 1, 0));

	// Translate Matrix
	glm::mat4 t = glm::translate(glm::mat4(1.0f),glm::vec3(0.f,0.f,-2.0f));

	// translate first, then rotate, then scale
	model = t * r * s;

	for (int i = 0;i <= 3; i++) {
	std::cout << glm::to_string(model[i]) << std::endl;
	}
	// Apply our 'model' matrix to the vertex
	glm::vec4 worlspace_vertex = model * vertex;

	std::cout << "\n" << "our vertex in world space \n";
	std::cout << glm::to_string(worlspace_vertex) << std::endl;

	//glm::vec3 A(3.0f,4.0f,0.0f);
 //   glm::vec3 B(0.0f,7.0f,0.0f);
	//glm::vec3 C = glm::cross(B, A);
	//
	//// cross product gives you = a perpendicular vector to 2 other vectors.
	//// dot = “how much they agree”
	//std::cout << "Cross product:" << glm::to_string(C) << std::endl;

	//std::cout << "A: " << glm::length(A) << std::endl;

	//std::cout << "A normalized: " << glm::to_string(glm::normalize(A)) << std::endl;

	//std::cout << "A-hat: " << glm::length(glm::normalize(A)) << std::endl;
	//float dotProduct = glm::dot(glm::normalize(A), glm::normalize(B));

	//std::cout << "dotproduct: " << dotProduct << "\n";
	//std::cout << glm::acos(dotProduct) * 180.0/M_PI<< std::endl;

	//std::cout << "B: " << glm::length(B) << std::endl;
}

// Globals
struct App {
	int mScreenWidth = 800;
	int mScreenHeight = 800;
	SDL_Window* mGraphicsApplicationWindow = nullptr;
	SDL_GLContext mOpenGLContext = nullptr;
	bool mQuit = false;
	// Program Object (for our shaders)
	GLuint mGraphicsPipelineShaderProgram = 0;
	// Create a single global camera;
	Camera mCamera;
};


struct Transform
{
	//glm::vec3 translation;
	glm::mat4 mModelMatrix{glm::mat4(1.0f)};
};

struct Mesh3D {
	// VAO
// Vertex Array Object(VA0)
//Vertex Array Objects encapsulate all of the itens needed to render an object.
// for example, we may have multiple vertex buffer objects(VBO) related to rendering one object
// The VAO allows us to setup the openGL state to render that object using correct layout
// and correct buffers with one call after being setup.
	GLuint mVertexArrayObject = 0;

	// VBO
	// Vertex Buffer Objects store infromation relating to vertices (e.g positions,normals ,textures)
	// VBOs are our mechanism for arranging geometry on the GPU
	GLuint mVertexBufferObject = 0;


	// IBO
	// This is used to store the array of indices that we want
	// to draw from,when we do indexed drawing.
	GLuint mIndexBufferObject = 0;
	// This is the graphics pipeline used with this mesh
	GLuint mPipeline = 0;
	Transform mTransform;


	float m_uRotate = 0.0f;
	float m_uScale = 0.5f;

};



App gApp; // Global Application
Mesh3D gMesh1;
Mesh3D gMesh2;

// Returns the location of a uniform variable based on its name
int FindUniformLocation(GLuint pipeline, const GLchar* name) {
	// Retrieve our location of our Model Matrix
	GLint location = glGetUniformLocation(pipeline, name);

	if (location < 0)
	{
		std::cerr << "Could not find " << name << endl;
		exit(EXIT_FAILURE);
	}

	return location;
}

/*
Translates a mesh -- updating its model matrix
*/

void MeshTranslate(Mesh3D* mesh,float x,float y,float z) {
	// Update our model matrix by applying a rotation after translation
	mesh->mTransform.mModelMatrix = glm::translate(mesh->mTransform.mModelMatrix, glm::vec3(x,y,z));
}

/*
Rotates a mesh about an arbitray 'axis' (i.e a vec3)
*/
void MeshRotate(Mesh3D* mesh,float angle,glm::vec3 axis) {
	mesh->mTransform.mModelMatrix = glm::rotate(
		mesh->mTransform.mModelMatrix,
         glm::radians(angle),
		axis);
}

/*
 Scale a mesh in a non-uniform way
*/
void MeshScale(Mesh3D* mesh, float x,float y,float z) {
	mesh->mTransform.mModelMatrix = glm::scale(
		mesh->mTransform.mModelMatrix,
		glm::vec3(x,y,z));
}

//mesh->m_uRotate -= 0.1f;
//std::cout << "gMesh1.m_uRotate: " << mesh->m_uRotate << std::endl;
//
//
//// Model transformation by translating our object into world space
//
//
//model = glm::rotate(model, glm::radians(mesh->m_uRotate), glm::vec3(0.0f, 1.0f, 0.0f));
//model = glm::scale(model, glm::vec3(mesh->m_uScale, mesh->m_uScale, mesh->m_uScale));
// 
void MeshCreate(Mesh3D* mesh) {
	const vector<GLfloat> vertexData{
		// First Triangle
		// vertexs            // Colors
		-0.5f,-0.5f,0.0f,     1.0f,0.0f,0.0f, //0  left
		0.5f,-0.5f,0.0f,      0.0f,1.0f,0.0f, //1  right
		-0.5f,0.5f,0.0f  ,      0.0f,0.0f,1.0f, //2 Top left

		// Second Triangle
		0.5f,0.5f,0.0f,      0.0f,0.0f,1.0f //3 Top right

	};

	// VAO
	glGenVertexArrays(1, &mesh->mVertexArrayObject);
	glBindVertexArray(mesh->mVertexArrayObject);

	// Start generating our VBO
	glGenBuffers(1, &mesh->mVertexBufferObject);
	glBindBuffer(GL_ARRAY_BUFFER, mesh->mVertexBufferObject);
	glBufferData(GL_ARRAY_BUFFER,
		vertexData.size() * sizeof(GLfloat),
		vertexData.data(),
		GL_STATIC_DRAW
	);

	const std::vector<GLuint> indexBufferData = {
		2,0,1,3,2,1
	};
	// Setup the Index Buffer Object (IB0 i.e EBO)
	glGenBuffers(1, &mesh->mIndexBufferObject);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh->mIndexBufferObject);
	// Populate our Index Buffer
	glBufferData(GL_ELEMENT_ARRAY_BUFFER,
		indexBufferData.size() * sizeof(GLuint),
		indexBufferData.data(),
		GL_STATIC_DRAW);


	// For our Given vertex array object , we need to tell OpenGL
	// how the information in our buffer will be used.

	glEnableVertexAttribArray(0);
	// we use 'glVertexAttribPointer' to figure out how we are going to move through the data

	// Stride = how many things you have parked together 
	//  the offset = the position data begins in the buffer.
	glVertexAttribPointer(0, 3, GL_FLOAT, false, sizeof(GLfloat) * 6, (void*)0);

	// Color information
	glEnableVertexAttribArray(1);
	// we use 'glVertexAttribPointer' to figure out how we are going to move through the data

	glVertexAttribPointer(1, 3, GL_FLOAT, false, sizeof(GLfloat) * 6, (void*)(sizeof(GLfloat) * 3));

	// Unbind our currently bound Vertex Array Object
	glBindVertexArray(0);
	// Disable any attributes we opened inour Vertex Attribute Array,
	// as we do not want to leave them open.
	glDisableVertexAttribArray(0);
	glDisableVertexAttribArray(1);
}

void MeshSetPipeline(Mesh3D* mesh,GLuint pipeline) {

	// Graphics pipeline setup
	mesh->mPipeline = pipeline;
}

/*
* DrawMesh
* The render function gets called once per loop.
* Typically this includes 'glDraw' related calls, and prevent setup of buffers
* for those calls
*/

void MeshDraw(Mesh3D* mesh) {
	if (mesh == nullptr) {
		return;
	}

	// Setup which graphics pipeline we are going to use
	glUseProgram(mesh->mPipeline);

	// Retrieve our location of our Model Matrix
	GLint u_ModelMatrixLocation = FindUniformLocation(gApp.mGraphicsPipelineShaderProgram, "u_ModelMatrix");

	glUniformMatrix4fv(u_ModelMatrixLocation, 1, GL_FALSE, &mesh->mTransform.mModelMatrix[0][0]);

	glm::mat4 view = gApp.mCamera.GetViewMatrix();

	// Handle the 'view' matrix
	// NOTE: often times we combine the model and the view matrix together to just send in 1 uniform.
	GLint u_ViewLocation = FindUniformLocation(gApp.mGraphicsPipelineShaderProgram, "u_ViewMatrix");

	glUniformMatrix4fv(u_ViewLocation, 1, GL_FALSE, &view[0][0]);

	 
	// Retrieve our location of our projection Matrix uniform
	glm::mat4 perspective = gApp.mCamera.GetProjectionMatrix();
	GLint u_ProjectionLocation = FindUniformLocation(gApp.mGraphicsPipelineShaderProgram, "u_Projection");

	glUniformMatrix4fv(u_ProjectionLocation, 1, GL_FALSE, &perspective[0][0]);


	// enable our attributes
	glBindVertexArray(mesh->mVertexArrayObject);

	// Render data
	//glDrawArrays(GL_TRIANGLES, 0, 6);
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
	//GLCheck(glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);)

	// Note: This is not necessary if we only have one graphics pipeline.
	glUseProgram(0);
}

void MeshDelete(Mesh3D* mesh) {
	glDeleteBuffers(1,&mesh->mVertexBufferObject);
	glDeleteVertexArrays(1, &mesh->mVertexArrayObject);
}

static void GLClearAllErrors() {
	while (glGetError() != GL_NO_ERROR) {

	}
}

// Returns true if we have an error
static bool GLCheckErrorStatus(const char* function,int line) {
	while (GLenum error = glGetError()) {
		std::cout << "OpenGl Error:"<< error 
			<< "\tLine: "<<line
			<<"\tfunction: "<< function << std::endl;
		return true;
	}
	return false;
}

#define GLCheck(x) GLClearAllErrors(); x; GLCheckErrorStatus(#x,__LINE__);

std::string LoadShaderAsString(const std::string& filename) {
	std::string result = "";
	std::string line = "";
	std::ifstream myFile(filename.c_str());
	if (myFile.is_open()) {
		while (std::getline(myFile, line)) {
			result += line + "\n";
		}
		myFile.close();
	}
	return result;
}


void Input() {
	static int mouseX=gApp.mScreenWidth/2;
	static int mouseY= gApp.mScreenHeight/2;

	SDL_Event e;

	while (SDL_PollEvent(&e) != 0) {
		if (e.type == SDL_QUIT) {
			gApp.mQuit = true;
		}
		else if (e.type == SDL_WINDOWEVENT && e.window.event == SDL_WINDOWEVENT_RESIZED) {
			glViewport(0, 0, e.window.data1, e.window.data2);
		}
		else if (e.type == SDL_MOUSEMOTION) {
			mouseX += e.motion.xrel;
			mouseY += e.motion.yrel;
			gApp.mCamera.MouseLook(mouseX, mouseY);
		}
	}


	//g_uOffset += 0.01f;
		//std::cout << "g_uOffset: " << g_uOffset << std::endl;

	// Retrieve keyboard state
	const Uint8* state = SDL_GetKeyboardState(NULL);

	float speed = 0.5f;
	if (state[SDL_SCANCODE_UP]) {
		gApp.mCamera.MoveForward(speed);
	}
	if (state[SDL_SCANCODE_DOWN]) {
		//g_uOffset -= 0.01f;
		//std::cout << "g_uOffset: " << g_uOffset << std::endl;
		gApp.mCamera.MoveBackward(speed);
	}
	 
	if (state[SDL_SCANCODE_LEFT]) {
		gApp.mCamera.MoveLeft(speed);
		
	}
	if (state[SDL_SCANCODE_RIGHT]) {
		gApp.mCamera.MoveRight(speed);
	}

	if (state[SDL_SCANCODE_ESCAPE]) {
	gApp.mQuit = true;
	}
}

void printSystemInfo() {
	std::cout << "OpenGL version: " << glGetString(GL_VERSION) << std::endl;
	std::cout << "GLSL version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;
	std::cout << "Vendor: " << glGetString(GL_VENDOR) << std::endl;
	std::cout << "Renderer: " << glGetString(GL_RENDERER) << std::endl;
}



GLuint CompileShader(GLuint type, const string& source) {
	GLuint shaderObject{};

	if (type == GL_VERTEX_SHADER) {
		shaderObject = glCreateShader(GL_VERTEX_SHADER);
	}
	else if (type == GL_FRAGMENT_SHADER)
	{
		shaderObject = glCreateShader(GL_FRAGMENT_SHADER);
	}
	const char* src = source.c_str();
	glShaderSource(shaderObject, 1, &src, nullptr);
	glCompileShader(shaderObject);

	int result;
	glGetShaderiv(shaderObject, GL_COMPILE_STATUS, &result);

	if (result == GL_FALSE) {
		int length;
		glGetShaderiv(shaderObject, GL_INFO_LOG_LENGTH, &length);
		char* errorMessages = new char[length];
		glGetShaderInfoLog(shaderObject, length, &length, errorMessages);

		if (type == GL_VERTEX_SHADER) {
			cout << "ERROR: GL_VERTEX_SHADER compilation failed!\n" << errorMessages << "\n";
		}
		else if (type == GL_FRAGMENT_SHADER) {
			cout << "ERROR: GL_FRAGMENT_SHADER compilation failed!\n" << errorMessages << "\n";
		}
		// Reclaim our memory
		delete[] errorMessages;
	  // delete our broken shader
		glDeleteShader(shaderObject);

		return 0;
	}


	return shaderObject;
};

GLuint CreateShaderProgram(const string& vertexshadersource,
	const string& fragmentshadersource) {
	GLuint programObject = glCreateProgram();

	GLuint myVertexShader = CompileShader(GL_VERTEX_SHADER, vertexshadersource);
	GLuint myFragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentshadersource);

	glAttachShader(programObject, myVertexShader);
	glAttachShader(programObject, myFragmentShader);
	glLinkProgram(programObject);

	// Validate our program
	glValidateProgram(programObject);
	// glDetachShader,glDeleteShader

	return programObject;
}

void CreateGraphicsPipeline() {
	std::string vertexShaderSource = LoadShaderAsString("default.vert");
	std::string fragmentShaderSource = LoadShaderAsString("default.frag");

	gApp.mGraphicsPipelineShaderProgram =
		CreateShaderProgram(vertexShaderSource,fragmentShaderSource);
}



void InitializeProgram(App* app) {
	// sdl creation
	if (SDL_Init(SDL_INIT_VIDEO) < 0) {
		cout << "SDL Initialization failed!" << endl;
		exit(1);
	}

	// 2. Set OpenGL attributes
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 5);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

	// 3. Create SDL Window with OpenGL support
	app -> mGraphicsApplicationWindow = SDL_CreateWindow(
		"SDL2 OpenGL",
		SDL_WINDOWPOS_CENTERED,
		SDL_WINDOWPOS_CENTERED,
		app-> mScreenHeight,
		app -> mScreenWidth,
		SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL);

	if (!app -> mGraphicsApplicationWindow) {
		cout << "failed to create the window" << endl;
		SDL_Quit();

		exit(1);
	}

	// 4. Create OpenGL Context
	app -> mOpenGLContext = SDL_GL_CreateContext(app -> mGraphicsApplicationWindow);

	if (!app -> mOpenGLContext) {
		cout << "Failed to create OpenGL context" << SDL_GetError() << endl;
		SDL_DestroyWindow(app -> mGraphicsApplicationWindow);
		SDL_Quit();
		exit(1);
	}

	// 5. Initialize GLAD
	if (!gladLoadGLLoader(SDL_GL_GetProcAddress)) {
		cout << "Failed to initialize GLAD" << endl;
		SDL_GL_DeleteContext(gApp.mOpenGLContext);
		SDL_DestroyWindow(app -> mGraphicsApplicationWindow);
		SDL_Quit();
		exit(1);
	}

	// Enable vsync
	SDL_GL_SetSwapInterval(1);

	// Print system information
	//printSystemInfo();

}

void MainLoop() {
	SDL_WarpMouseInWindow(gApp.mGraphicsApplicationWindow, gApp.mScreenWidth / 2, gApp.mScreenHeight / 2);
	SDL_SetRelativeMouseMode(SDL_TRUE);

	while (!gApp.mQuit) {
		// Event Handling
		Input();

		glDisable(GL_DEPTH_TEST);
		glDisable(GL_CULL_FACE);

		glViewport(0, 0, gApp.mScreenWidth, gApp.mScreenHeight);
		glClearColor(1.f, 1.f, 0.f, 1.f);

		glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);

		// Update our meshes prior to drawing
		static float rotate = 0.5f;

		MeshRotate(&gMesh1, rotate, glm::vec3(0.0f, 1.0f, 0.0f));
		MeshRotate(&gMesh2, -rotate, glm::vec3(0.0f, 1.0f, 0.0f));

		// Draw calls in OpenGL
	  /*
	   When we 'draw' in OpenGL, this activates the graphics pipeline.
	  */


		MeshDraw(&gMesh1);
		MeshDraw(&gMesh2);


		// OpenGL rendering
		//glViewport(0, 0, 800, 600);  

		//glClearColor(0.1f, 0.2f, 0.4f, 1.0f);  // Dark blue
		//glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// Your OpenGL drawing code would go here
		SDL_GL_SwapWindow(gApp.mGraphicsApplicationWindow);
	}
}

void CleanUp() {
	// Destroy our SDL2 Window
	SDL_DestroyWindow(gApp.mGraphicsApplicationWindow);
	gApp.mGraphicsApplicationWindow = nullptr;

	MeshDelete(&gMesh1);

	// Delete our Graphics pipeline
	glDeleteProgram(gApp.mGraphicsPipelineShaderProgram);
	
	// Quit SDL subsystems
	SDL_Quit();
}

int main(int argc, char* argv[]) {
	//GlmBegginer();


	// 1. Initialize SDL
	InitializeProgram(&gApp);

	// Setup our camera
	gApp.mCamera.SetProjectionMatrix(glm::radians(45.0f),
		(float)gApp.mScreenWidth/ (float)gApp.mScreenHeight,
		0.1f,
        10.0f);

	MeshCreate(&gMesh1);
	MeshTranslate(&gMesh1, 0.0f, 0.0f, -2.0f);
	MeshScale(&gMesh1, 1.0f, 1.0f, 1.0f);

	MeshCreate(&gMesh2);
	MeshTranslate(&gMesh2,0.0f,0.0f,-4.0f);
	MeshScale(&gMesh2,1.0f,2.0f,1.0f);

	CreateGraphicsPipeline();

	MeshSetPipeline(&gMesh1, gApp.mGraphicsPipelineShaderProgram);
	MeshSetPipeline(&gMesh2, gApp.mGraphicsPipelineShaderProgram);

	// Main rendering loop
	MainLoop();


	CleanUp();

	return 0;
}