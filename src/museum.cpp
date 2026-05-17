#include <glad/glad.h>
#include <GLFW/glfw3.h>
#define STB_IMAGE_IMPLEMENTATION
#include <learnopengl/stb_image.h>
#undef STB_IMAGE_IMPLEMENTATION
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <learnopengl/shader_m.h>
#include <learnopengl/camera.h>
#include <learnopengl/model.h> 

#include <ft2build.h>
#include FT_FREETYPE_H
#include <map>
#include <iostream>
#include <string>
#include <cmath> 

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow *window);
unsigned int loadTexture(const char *path);
bool checkCollision(glm::vec3 pos);

unsigned int compileTextShader(); 
unsigned int compileText3DShader(); 
unsigned int compileUIShader(); 

struct Character { 
    unsigned int TextureID; 
    glm::ivec2 Size; 
    glm::ivec2 Bearing; 
    unsigned int Advance; 
};

// --- STRUKTUR DATA UNTUK MENCEGAH FOTO GEPENG ---
struct TextureInfo {
    unsigned int id;
    float width;
    float height;
};

TextureInfo createFallbackTexture();
TextureInfo loadFotoSafe(std::string filename, TextureInfo fallback);

std::map<GLchar, Character> CharactersBold; 
std::map<GLchar, Character> CharactersCambria;
unsigned int textVAO, textVBO, uiVAO, uiVBO; 

void loadFont(const char* fontPath, std::map<GLchar, Character>& fontMap, int fontSize);
void RenderText(unsigned int shaderID, std::map<GLchar, Character>& fontMap, std::string text, float x, float y, float scale, glm::vec3 color);
void RenderText3D(unsigned int shaderID, std::map<GLchar, Character>& fontMap, std::string text, glm::mat4 model, glm::vec3 color);
void RenderUIBox(unsigned int shaderID, float x, float y, float w, float h, glm::vec4 color); 

const unsigned int SCR_WIDTH = 1280; 
const unsigned int SCR_HEIGHT = 720;
bool showUI = false; 
int activeExhibit = -1; 
bool eKeyPressed = false; 

// --- POSISI BARANG MUSEUM ---
glm::vec3 exhibitPositions[6] = { 
    glm::vec3(-10.0f, 0.0f, 0.0f), 
    glm::vec3(-10.0f, 0.0f, -8.0f), 
    glm::vec3(-10.0f, 0.0f,-16.0f), 
    glm::vec3(10.0f, 0.0f, 0.0f), 
    glm::vec3(10.0f, 0.0f, -8.0f), 
    glm::vec3(10.0f, 0.0f,-16.0f) 
};
glm::vec3 mainframePos = glm::vec3(0.0f, -0.4f, -22.5f);

glm::vec3 benchPositions[3] = { 
    glm::vec3(0.0f, 0.0f, 4.0f), 
    glm::vec3(0.0f, 0.0f, -3.0f), 
    glm::vec3(0.0f, 0.0f, -10.0f) 
};

glm::vec3 pillarPositions[10] = { 
    glm::vec3(-12.5f, 0.0f, 4.0f), 
    glm::vec3(-12.5f, 0.0f, -4.0f), 
    glm::vec3(-12.5f, 0.0f, -12.0f), 
    glm::vec3(-12.5f, 0.0f, -20.0f), 
    glm::vec3(12.5f, 0.0f, 4.0f), 
    glm::vec3(12.5f, 0.0f, -4.0f), 
    glm::vec3(12.5f, 0.0f, -12.0f), 
    glm::vec3(12.5f, 0.0f, -20.0f), 
    glm::vec3(-6.0f, 0.0f, 9.1f), 
    glm::vec3(6.0f, 0.0f, 9.1f) 
};

Camera camera(glm::vec3(0.0f, 3.5f, 33.0f)); 
float lastX = SCR_WIDTH / 2.0f; 
float lastY = SCR_HEIGHT / 2.0f; 
bool firstMouse = true;
float deltaTime = 0.0f; 
float lastFrame = 0.0f; 

float doorAngle = 0.0f;

// --- AESTHETIC COLORS ---
glm::vec3 ELEGANT_GOLD = glm::vec3(0.88f, 0.73f, 0.25f); 
glm::vec3 ONYX_BLACK = glm::vec3(0.08f, 0.08f, 0.08f);
glm::vec3 SILVER = glm::vec3(0.75f, 0.75f, 0.75f); 
glm::vec3 VELVET_RED = glm::vec3(0.5f, 0.0f, 0.15f); 
glm::vec3 DARK_BURGUNDY = glm::vec3(0.22f, 0.02f, 0.06f); 
glm::vec3 GLASS_BLUE = glm::vec3(0.7f, 0.85f, 1.0f); 
glm::vec3 PORCELAIN_WHITE = glm::vec3(0.85f, 0.85f, 0.9f);

int main()
{
    glfwInit(); 
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); 
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3); 
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "RetroTech Virtual Exhibition", NULL, NULL);
    if (window == NULL) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window); 
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback); 
    glfwSetCursorPosCallback(window, mouse_callback); 
    glfwSetScrollCallback(window, scroll_callback); 
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

    glEnable(GL_DEPTH_TEST); 
    glEnable(GL_BLEND); 
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    Shader museumShader("C:/Museum - Copy/src/museum.vs", "C:/Museum - Copy/src/museum.fs");
    unsigned int textShaderID = compileTextShader();
    unsigned int text3DShaderID = compileText3DShader(); 
    unsigned int uiShaderID = compileUIShader(); 
    
    loadFont("C:/Museum - Copy/Boldonse-Regular.ttf", CharactersBold, 48); 
    loadFont("C:/Museum - Copy/cambria.ttc", CharactersCambria, 36);       
    
    glGenVertexArrays(1, &textVAO); glGenBuffers(1, &textVBO); 
    glBindVertexArray(textVAO); glBindBuffer(GL_ARRAY_BUFFER, textVBO); 
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, NULL, GL_DYNAMIC_DRAW); 
    glEnableVertexAttribArray(0); glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0); 
    glBindBuffer(GL_ARRAY_BUFFER, 0); glBindVertexArray(0);

    glGenVertexArrays(1, &uiVAO); glGenBuffers(1, &uiVBO); 
    glBindVertexArray(uiVAO); glBindBuffer(GL_ARRAY_BUFFER, uiVBO); 
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 2, NULL, GL_DYNAMIC_DRAW); 
    glEnableVertexAttribArray(0); glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), 0); 
    glBindBuffer(GL_ARRAY_BUFFER, 0); glBindVertexArray(0);

    Model mainframeModel("C:/Museum - Copy/src/asset/ibm_1401/ibm_1401.obj"); 
    Model macModel("C:/Museum - Copy/src/asset/macinthos/macinthos.obj"); 
    Model commodoreModel("C:/Museum - Copy/src/asset/commodore/commodore 64 (blend 3_6).obj");
    Model enigmaModel("C:/Museum - Copy/src/asset/enigma-machine-1934/enigma-machine-750-EDIT-final-textured-cropped.obj");
    Model typewriterModel("C:/Museum - Copy/src/asset/typewriter/1930-type-typewriter.obj");
    Model floppyModel("C:/Museum - Copy/src/asset/floppy-disk-windows-95/model.obj");
    Model nokiaModel("C:/Museum - Copy/src/asset/nokia_3310_lowpoly/nokia.obj");
    Model sanyoModel("C:/Museum - Copy/src/asset/tape_recorder/sanyo-m2511-vintage-cassette-tape-recorder.obj");
    Model atariModel("C:/Museum - Copy/src/asset/atari-2600/atari2600 (blend 3_6).obj");

    float vertices[] = {
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f,  0.0f,  
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f,  0.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f,  1.0f,  
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f,  1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f,  1.0f, 
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f,  0.0f,  
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f,  0.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f,  1.0f,  
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f,  1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f,  1.0f, 
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f,  0.0f, 
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  1.0f,  1.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f,  1.0f, 
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f,  1.0f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.0f,  0.0f, 
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f,  0.0f,
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f,  0.0f,  
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  1.0f,  1.0f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f,  1.0f,  
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f,  1.0f,
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.0f,  0.0f,  
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f,  0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f,  1.0f,  
         0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  1.0f,  1.0f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f,  0.0f,  
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f,  0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.0f,  0.0f, 
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f,  1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f,  1.0f,  
         0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  1.0f,  1.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f,  0.0f,  
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f,  0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.0f,  0.0f, 
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f,  1.0f
    };

    float tiledVertices[288];
    for(int i=0; i<288; i++) {
        tiledVertices[i] = vertices[i];
        if (i % 8 == 6 || i % 8 == 7) { tiledVertices[i] *= 6.0f; }
    }

    float doorVertices[288];
    for(int i=0; i<288; i+=8) {
        doorVertices[i] = vertices[i]; doorVertices[i+1] = vertices[i+1]; doorVertices[i+2] = vertices[i+2];
        doorVertices[i+3] = vertices[i+3]; doorVertices[i+4] = vertices[i+4]; doorVertices[i+5] = vertices[i+5];
        doorVertices[i+6] = vertices[i+7]; doorVertices[i+7] = vertices[i+6]; 
    }

    unsigned int VAO, VBO, tiledVAO, tiledVBO, doorVAO, doorVBO;
    
    glGenVertexArrays(1, &VAO); glGenBuffers(1, &VBO); 
    glBindVertexArray(VAO); glBindBuffer(GL_ARRAY_BUFFER, VBO); 
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0); glEnableVertexAttribArray(0); 
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float))); glEnableVertexAttribArray(1); 
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float))); glEnableVertexAttribArray(2);

    glGenVertexArrays(1, &tiledVAO); glGenBuffers(1, &tiledVBO); 
    glBindVertexArray(tiledVAO); glBindBuffer(GL_ARRAY_BUFFER, tiledVBO); 
    glBufferData(GL_ARRAY_BUFFER, sizeof(tiledVertices), tiledVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0); glEnableVertexAttribArray(0); 
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float))); glEnableVertexAttribArray(1); 
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float))); glEnableVertexAttribArray(2);

    glGenVertexArrays(1, &doorVAO); glGenBuffers(1, &doorVBO); 
    glBindVertexArray(doorVAO); glBindBuffer(GL_ARRAY_BUFFER, doorVBO); 
    glBufferData(GL_ARRAY_BUFFER, sizeof(doorVertices), doorVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0); glEnableVertexAttribArray(0); 
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float))); glEnableVertexAttribArray(1); 
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float))); glEnableVertexAttribArray(2);

    museumShader.use(); 
    museumShader.setInt("material.diffuse", 0); 
    museumShader.setInt("material.specular", 1);
    
    unsigned int texLantaiDalam = loadTexture("C:/Museum - Copy/src/asset/texture_lantai/oak_veneer_01_diff_4k.jpg"); 
    unsigned int texLantaiLuar  = loadTexture("C:/Museum - Copy/src/asset/texture_luar/Wood027_2K-JPG_Color.jpg"); 
    unsigned int texTembok      = loadTexture("C:/Museum - Copy/src/asset/texture_tembok/marble_01_diff_4k.jpg"); 
    unsigned int texPilar       = loadTexture("C:/Museum - Copy/src/asset/texture_pilar/Plaster001_2K-JPG_Color.jpg"); 
    unsigned int texAtapDalam   = loadTexture("C:/Museum - Copy/src/asset/texture_atapdalam/Tiles108_2K-JPG_Color.jpg"); 
    unsigned int texAtapLuar    = loadTexture("C:/Museum - Copy/src/asset/texture_atapluar/Wood063_2K-JPG_Color.jpg"); 
    unsigned int texPintu       = loadTexture("C:/Museum - Copy/src/asset/texture_pintu/Wood051_2K-JPG_Color.jpg"); 
    
    unsigned int ibmTexture = loadTexture("C:/Museum - Copy/src/asset/ibm_1401/ibm_1401.png"); 
    unsigned int macTexture = loadTexture("C:/Museum - Copy/src/asset/macinthos/textures/computer_diffuse.png"); 

    // --- MUAT 7 FOTO BINGKAI SECARA OTOMATIS MENCEGAH GEPENG ---
    TextureInfo fallbackSafe = createFallbackTexture();
    TextureInfo texFoto[7];
    texFoto[0] = loadFotoSafe("foto1.jpg", fallbackSafe);
    texFoto[1] = loadFotoSafe("foto2.jpg", fallbackSafe);
    texFoto[2] = loadFotoSafe("foto3.jpg", fallbackSafe);
    texFoto[3] = loadFotoSafe("foto4.jpg", fallbackSafe);
    texFoto[4] = loadFotoSafe("foto5.jpg", fallbackSafe);
    texFoto[5] = loadFotoSafe("foto6.jpg", fallbackSafe);
    texFoto[6] = loadFotoSafe("foto7.jpg", fallbackSafe);

    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = static_cast<float>(glfwGetTime()); 
        deltaTime = currentFrame - lastFrame; 
        if(deltaTime > 0.1f) deltaTime = 0.1f; 
        lastFrame = currentFrame;
        
        processInput(window);

        float targetY = 1.5f; 
        if (camera.Position.z > 11.5f && camera.Position.z <= 16.5f) { targetY = 1.5f + ((camera.Position.z - 11.5f) / 5.0f) * 2.0f; } 
        else if (camera.Position.z > 16.5f) { targetY = 3.5f; }
        camera.Position.y = glm::mix(camera.Position.y, targetY, deltaTime * 15.0f); 

        int nearExhibit = -1; 
        float distIBM = glm::distance(camera.Position, glm::vec3(0.0f, camera.Position.y, -20.0f)); 
        float distMac = glm::distance(camera.Position, glm::vec3(-5.0f, camera.Position.y, -20.0f)); 
        float distCom = glm::distance(camera.Position, glm::vec3(5.5f, camera.Position.y, -20.0f));
        float distNPC = glm::distance(camera.Position, glm::vec3(0.0f, camera.Position.y, 20.0f)); 
        
        if (distNPC < 2.5f) { nearExhibit = 9; }
        else if(distIBM < 3.2f) nearExhibit = 0; 
        else if(distMac < 3.2f) nearExhibit = 1; 
        else if(distCom < 3.2f) nearExhibit = 2;
        else {
            for(int i=0; i<6; i++) {
                if(glm::distance(camera.Position, exhibitPositions[i] + glm::vec3(0.0f, camera.Position.y, 0.0f)) < 4.5f) { nearExhibit = 3 + i; break; }
            }
        }
        
        if (nearExhibit == -1) showUI = false; 
        if(glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) { 
            if(!eKeyPressed && nearExhibit != -1) { showUI = !showUI; activeExhibit = nearExhibit; eKeyPressed = true; } 
        } else { eKeyPressed = false; }

        doorAngle = glm::mix(doorAngle, (glm::length(glm::vec3(camera.Position.x, 0.0f, camera.Position.z) - glm::vec3(0.0f, 0.0f, 8.0f)) < 6.0f) ? glm::radians(85.0f) : 0.0f, deltaTime * 4.0f);

        glClearColor(0.05f, 0.05f, 0.05f, 1.0f); 
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        museumShader.use(); 
        museumShader.setVec3("viewPos", camera.Position); 
        museumShader.setFloat("material.shininess", 128.0f); 
        museumShader.setFloat("alpha", 1.0f);
        
        museumShader.setVec3("dirLight.direction", 0.0f, -1.0f, -0.5f); 
        museumShader.setVec3("dirLight.ambient", 0.15f, 0.15f, 0.15f); 
        museumShader.setVec3("dirLight.diffuse", 0.35f, 0.35f, 0.35f); 
        museumShader.setVec3("dirLight.specular", 0.3f, 0.3f, 0.3f);

        glm::vec3 pointLightColors[] = { glm::vec3(1.0f, 0.8f, 0.5f), glm::vec3(0.2f, 0.5f, 1.0f), glm::vec3(1.0f, 0.8f, 0.5f), glm::vec3(0.2f, 0.5f, 1.0f) };
        glm::vec3 pointLightPos[] = { glm::vec3(0.0f, 10.0f,  9.0f), glm::vec3(0.0f, 10.0f,  0.0f), glm::vec3(0.0f, 10.0f, -10.0f), glm::vec3(0.0f, 10.0f,-20.0f) };
        for(int i = 0; i < 4; i++) { 
            std::string num = std::to_string(i); museumShader.setVec3("pointLights[" + num + "].position", pointLightPos[i]); museumShader.setVec3("pointLights[" + num + "].ambient", pointLightColors[i] * 0.1f); museumShader.setVec3("pointLights[" + num + "].diffuse", pointLightColors[i] * 0.8f); museumShader.setVec3("pointLights[" + num + "].specular", pointLightColors[i]); museumShader.setFloat("pointLights[" + num + "].constant", 1.0f); museumShader.setFloat("pointLights[" + num + "].linear", 0.022f); museumShader.setFloat("pointLights[" + num + "].quadratic", 0.0019f); 
        }
        
        museumShader.setVec3("pointLights[4].position", glm::vec3(0.0f, 12.0f, 25.0f)); museumShader.setVec3("pointLights[4].ambient", 0.2f, 0.2f, 0.2f); museumShader.setVec3("pointLights[4].diffuse", 1.0f, 0.9f, 0.7f); museumShader.setVec3("pointLights[4].specular", 1.0f, 1.0f, 1.0f); museumShader.setFloat("pointLights[4].constant", 1.0f); museumShader.setFloat("pointLights[4].linear", 0.022f); museumShader.setFloat("pointLights[4].quadratic", 0.0019f);
        museumShader.setVec3("pointLights[5].position", glm::vec3(20.0f, 10.0f, -10.0f)); museumShader.setVec3("pointLights[5].ambient", 0.2f, 0.2f, 0.2f); museumShader.setVec3("pointLights[5].diffuse", 1.0f, 0.95f, 0.9f); museumShader.setVec3("pointLights[5].specular", 1.0f, 1.0f, 1.0f); museumShader.setFloat("pointLights[5].constant", 1.0f); museumShader.setFloat("pointLights[5].linear", 0.022f); museumShader.setFloat("pointLights[5].quadratic", 0.0019f);

        for(int i = 0; i < 6; i++) { 
            std::string num = std::to_string(i); museumShader.setVec3("spotLights[" + num + "].position", exhibitPositions[i] + glm::vec3(0.0f, 5.0f, 0.0f)); museumShader.setVec3("spotLights[" + num + "].direction", glm::vec3(0.0f, -1.0f, 0.0f)); museumShader.setVec3("spotLights[" + num + "].ambient", 0.1f, 0.1f, 0.1f); museumShader.setVec3("spotLights[" + num + "].diffuse", 1.0f, 0.9f, 0.7f); museumShader.setVec3("spotLights[" + num + "].specular", 1.0f, 1.0f, 1.0f); museumShader.setFloat("spotLights[" + num + "].constant", 1.0f); museumShader.setFloat("spotLights[" + num + "].linear", 0.045f); museumShader.setFloat("spotLights[" + num + "].quadratic", 0.0075f); museumShader.setFloat("spotLights[" + num + "].cutOff", glm::cos(glm::radians(25.0f))); museumShader.setFloat("spotLights[" + num + "].outerCutOff", glm::cos(glm::radians(35.0f))); 
        }
        
        glm::vec3 vipSpotPos[3] = { mainframePos + glm::vec3(-2.0f, 6.0f, 0.0f), mainframePos + glm::vec3(0.0f, 6.0f, 0.0f), mainframePos + glm::vec3(2.0f, 6.0f, 0.0f) };
        for(int i = 0; i < 3; i++) { 
            std::string num = std::to_string(i + 6); museumShader.setVec3("spotLights[" + num + "].position", vipSpotPos[i]); museumShader.setVec3("spotLights[" + num + "].direction", glm::vec3(0.0f, -1.0f, 0.0f)); museumShader.setVec3("spotLights[" + num + "].ambient", 0.1f, 0.1f, 0.1f); museumShader.setVec3("spotLights[" + num + "].diffuse", 1.0f, 0.8f, 0.5f); museumShader.setVec3("spotLights[" + num + "].specular", 1.0f, 1.0f, 1.0f); museumShader.setFloat("spotLights[" + num + "].constant", 1.0f); museumShader.setFloat("spotLights[" + num + "].linear", 0.045f); museumShader.setFloat("spotLights[" + num + "].quadratic", 0.0075f); museumShader.setFloat("spotLights[" + num + "].cutOff", glm::cos(glm::radians(35.0f))); museumShader.setFloat("spotLights[" + num + "].outerCutOff", glm::cos(glm::radians(45.0f))); 
        }

        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f); 
        glm::mat4 view = camera.GetViewMatrix(); 
        museumShader.setMat4("projection", projection); 
        museumShader.setMat4("view", view); 
        
        glm::mat4 model;

        // ==========================================
        // --- 1. RENDER LANTAI ---
        // ==========================================
        glBindVertexArray(tiledVAO); 
        museumShader.setFloat("hasTexture", 1.0f); museumShader.setFloat("hasSpecular", 0.0f); glActiveTexture(GL_TEXTURE0); museumShader.setVec3("objectColor", glm::vec3(1.0f, 1.0f, 1.0f)); 
        
        glBindTexture(GL_TEXTURE_2D, texLantaiDalam); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -0.5f, -9.25f)); model = glm::scale(model, glm::vec3(29.0f, 1.0f, 34.5f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
        
        glBindTexture(GL_TEXTURE_2D, texLantaiLuar); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -0.5f, 9.75f)); model = glm::scale(model, glm::vec3(29.0f, 1.0f, 3.5f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 

        for(int i=0; i<10; i++) {
            float stepDepth = 5.0f / 10.0f;  
            float totalHeight = 0.0f + ((i + 1) * (2.0f / 10.0f)) - (-1.0f); 
            float tY = -1.0f + (totalHeight / 2.0f); 
            float tZ = 11.5f + (i * stepDepth) + (stepDepth / 2.0f);
            model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, tY, tZ)); model = glm::scale(model, glm::vec3(29.0f, totalHeight, stepDepth)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        }
        
        model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 1.5f, 27.25f)); model = glm::scale(model, glm::vec3(29.0f, 1.0f, 21.5f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 

        // Lantai Lorong Restroom Kanan
        glBindTexture(GL_TEXTURE_2D, texLantaiDalam); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(17.25f, -0.5f, -10.0f)); model = glm::scale(model, glm::vec3(5.5f, 1.0f, 6.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
        // Lantai Cabang Restroom (T-Junction)
        model = glm::translate(glm::mat4(1.0f), glm::vec3(22.5f, -0.5f, -10.0f)); model = glm::scale(model, glm::vec3(5.0f, 1.0f, 20.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 

        // ==========================================
        // --- 2. RENDER TEMBOK FULL TEXTURE ---
        // ==========================================
        glBindTexture(GL_TEXTURE_2D, texTembok); 
        museumShader.setVec3("objectColor", glm::vec3(0.9f, 0.9f, 0.9f));
        
        // Tembok Kiri Full (Main Hall)
        model = glm::translate(glm::mat4(1.0f), glm::vec3(-14.5f, 9.5f, 4.0f)); model = glm::scale(model, glm::vec3(2.0f, 25.0f, 80.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
        
        // TEMBOK KANAN LORONG (DIJEBOL BUAT RESTROOM GAP Z=-7 to Z=-13)
        model = glm::translate(glm::mat4(1.0f), glm::vec3(14.5f, 9.5f, 16.25f)); model = glm::scale(model, glm::vec3(2.0f, 25.0f, 46.5f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(14.5f, 9.5f, -20.75f)); model = glm::scale(model, glm::vec3(2.0f, 25.0f, 15.5f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
        // Lintel Atas Pintu Restroom (Tembok Nyambung di atas gap)
        model = glm::translate(glm::mat4(1.0f), glm::vec3(14.5f, 14.5f, -10.0f)); model = glm::scale(model, glm::vec3(2.0f, 11.0f, 6.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 

        // TEMBOK DALAM RESTROOM (SIMPLE T-SHAPE CLEAN & RAPI AIRTIGHT)
        model = glm::translate(glm::mat4(1.0f), glm::vec3(17.75f, 4.5f, -6.5f)); model = glm::scale(model, glm::vec3(4.5f, 10.0f, 1.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(17.75f, 4.5f, -13.5f)); model = glm::scale(model, glm::vec3(4.5f, 10.0f, 1.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(22.5f, 4.5f, 0.5f)); model = glm::scale(model, glm::vec3(5.0f, 10.0f, 1.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(22.5f, 4.5f, -20.5f)); model = glm::scale(model, glm::vec3(5.0f, 10.0f, 1.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(25.5f, 4.5f, -10.0f)); model = glm::scale(model, glm::vec3(1.0f, 10.0f, 22.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(19.5f, 4.5f, -3.0f)); model = glm::scale(model, glm::vec3(1.0f, 10.0f, 6.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(19.5f, 4.5f, -17.0f)); model = glm::scale(model, glm::vec3(1.0f, 10.0f, 6.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 

        // Tembok Depan & Belakang Lobi
        model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 9.5f, -28.5f)); model = glm::scale(model, glm::vec3(40.0f, 25.0f, 2.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 9.5f, 38.5f)); model = glm::scale(model, glm::vec3(40.0f, 25.0f, 2.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(-9.5f, 5.0f, 8.0f)); model = glm::scale(model, glm::vec3(9.5f, 10.0f, 1.5f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(9.5f, 5.0f, 8.0f)); model = glm::scale(model, glm::vec3(9.5f, 10.0f, 1.5f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 15.0f, 8.0f)); model = glm::scale(model, glm::vec3(40.0f, 10.0f, 2.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 16.0f, 5.0f)); model = glm::scale(model, glm::vec3(40.0f, 4.0f, 2.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 

        museumShader.setFloat("hasTexture", 0.0f); 
        museumShader.setVec3("objectColor", ONYX_BLACK);
        model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 19.5f, 0.0f)); model = glm::scale(model, glm::vec3(80.0f, 1.0f, 100.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);

        glBindVertexArray(VAO);

        // ==========================================
        // --- LIS DINDING & ATAP ---
        // ==========================================
        museumShader.setFloat("hasTexture", 0.0f);
        museumShader.setVec3("objectColor", ELEGANT_GOLD);
        
        model = glm::translate(glm::mat4(1.0f), glm::vec3(-13.4f, 0.1f, -12.0f)); model = glm::scale(model, glm::vec3(0.2f, 0.2f, 32.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        model = glm::translate(glm::mat4(1.0f), glm::vec3(13.4f, 0.1f, -0.5f)); model = glm::scale(model, glm::vec3(0.2f, 0.2f, 19.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        model = glm::translate(glm::mat4(1.0f), glm::vec3(13.4f, 0.1f, -20.5f)); model = glm::scale(model, glm::vec3(0.2f, 0.2f, 15.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.1f, -27.4f)); model = glm::scale(model, glm::vec3(27.0f, 0.2f, 0.2f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);

        model = glm::translate(glm::mat4(1.0f), glm::vec3(-13.4f, 13.7f, -12.0f)); model = glm::scale(model, glm::vec3(0.2f, 0.2f, 32.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        model = glm::translate(glm::mat4(1.0f), glm::vec3(13.4f, 13.7f, -0.5f)); model = glm::scale(model, glm::vec3(0.2f, 0.2f, 19.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        model = glm::translate(glm::mat4(1.0f), glm::vec3(13.4f, 13.7f, -20.5f)); model = glm::scale(model, glm::vec3(0.2f, 0.2f, 15.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 13.7f, -27.4f)); model = glm::scale(model, glm::vec3(27.0f, 0.2f, 0.2f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);

        // ==========================================
        // --- BINGKAI EMAS + FOTO (ANTI GEPENG & ANTI TIDUR) ---
        // ==========================================
        int pIndex = 0; 
        
        // LOOP LORONG (KIRI & KANAN)
        for (int i = 0; i < 3; i++) {
            float zPos = 0.0f - (i * 8.0f); 
            
            // --- 1. FRAME KIRI LORONG ---
            museumShader.setFloat("hasTexture", 0.0f);
            museumShader.setVec3("objectColor", ELEGANT_GOLD); 
            model = glm::translate(glm::mat4(1.0f), glm::vec3(-13.4f, 6.0f, zPos)); 
            model = glm::scale(model, glm::vec3(0.1f, 4.0f, 3.0f)); // Z=3.0 (lebar), Y=4.0 (tinggi)
            museumShader.setMat4("model", model); 
            glDrawArrays(GL_TRIANGLES, 0, 36);
            
            // BACKGROUND HITAM KIRI
            museumShader.setVec3("objectColor", ONYX_BLACK); 
            model = glm::translate(glm::mat4(1.0f), glm::vec3(-13.35f, 6.0f, zPos)); 
            model = glm::scale(model, glm::vec3(0.1f, 3.6f, 2.6f)); // Batas area aman foto
            museumShader.setMat4("model", model); 
            glDrawArrays(GL_TRIANGLES, 0, 36);

            // FOTO KIRI (Diputar dengan rapi, otomatis menyesuaikan orientasi)
            TextureInfo tInfo = texFoto[pIndex++];
            float fW = 2.6f; float fH = 3.6f; // Area maksimal
            float iW = tInfo.width; float iH = tInfo.height;
            float finalW = fW; float finalH = fW * (iH / iW);
            if (finalH > fH) { finalH = fH; finalW = fH * (iW / iH); } // Kalkulasi rasio asli agar tak gepeng

            museumShader.setFloat("hasTexture", 1.0f); 
            museumShader.setVec3("objectColor", glm::vec3(1.0f));
            glBindTexture(GL_TEXTURE_2D, tInfo.id);
            model = glm::translate(glm::mat4(1.0f), glm::vec3(-13.30f, 6.0f, zPos)); 
            model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f)); // Putar hanya untuk menghadap lorong
            model = glm::scale(model, glm::vec3(finalW, finalH, 0.1f)); 
            museumShader.setMat4("model", model); 
            glDrawArrays(GL_TRIANGLES, 0, 36);

            // --- 2. FRAME KANAN LORONG (Kecuali pintu Restroom di tengah) ---
            if (i != 1) { 
                museumShader.setFloat("hasTexture", 0.0f);
                museumShader.setVec3("objectColor", ELEGANT_GOLD); 
                model = glm::translate(glm::mat4(1.0f), glm::vec3(13.4f, 6.0f, zPos)); 
                model = glm::scale(model, glm::vec3(0.1f, 4.0f, 3.0f)); 
                museumShader.setMat4("model", model); 
                glDrawArrays(GL_TRIANGLES, 0, 36);
                
                museumShader.setVec3("objectColor", ONYX_BLACK); 
                model = glm::translate(glm::mat4(1.0f), glm::vec3(13.35f, 6.0f, zPos)); 
                model = glm::scale(model, glm::vec3(0.1f, 3.6f, 2.6f)); 
                museumShader.setMat4("model", model); 
                glDrawArrays(GL_TRIANGLES, 0, 36);
                
                TextureInfo tInfoR = texFoto[pIndex++];
                float finalWR = fW; float finalHR = fW * (tInfoR.height / tInfoR.width);
                if (finalHR > fH) { finalHR = fH; finalWR = fH * (tInfoR.width / tInfoR.height); }

                museumShader.setFloat("hasTexture", 1.0f); 
                museumShader.setVec3("objectColor", glm::vec3(1.0f));
                glBindTexture(GL_TEXTURE_2D, tInfoR.id);
                model = glm::translate(glm::mat4(1.0f), glm::vec3(13.30f, 6.0f, zPos)); 
                model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f)); // Putar menghadap lorong kanan
                model = glm::scale(model, glm::vec3(finalWR, finalHR, 0.1f)); 
                museumShader.setMat4("model", model); 
                glDrawArrays(GL_TRIANGLES, 0, 36);
            }
        }
        
        // --- 3. FRAME LOBI DEPAN KIRI ---
        museumShader.setFloat("hasTexture", 0.0f);
        museumShader.setVec3("objectColor", ELEGANT_GOLD); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(-5.5f, 6.0f, -27.4f)); 
        model = glm::scale(model, glm::vec3(4.0f, 4.0f, 0.1f)); 
        museumShader.setMat4("model", model); 
        glDrawArrays(GL_TRIANGLES, 0, 36);
        
        museumShader.setVec3("objectColor", ONYX_BLACK); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(-5.5f, 6.0f, -27.35f)); 
        model = glm::scale(model, glm::vec3(3.6f, 3.6f, 0.1f)); 
        museumShader.setMat4("model", model); 
        glDrawArrays(GL_TRIANGLES, 0, 36);

        TextureInfo tInfoL = texFoto[pIndex++];
        float fWL = 3.6f; float fHL = 3.6f; // Area Lobi 3.6 x 3.6
        float finalWL = fWL; float finalHL = fWL * (tInfoL.height / tInfoL.width);
        if (finalHL > fHL) { finalHL = fHL; finalWL = fHL * (tInfoL.width / tInfoL.height); }

        museumShader.setFloat("hasTexture", 1.0f); 
        museumShader.setVec3("objectColor", glm::vec3(1.0f));
        glBindTexture(GL_TEXTURE_2D, tInfoL.id);
        model = glm::translate(glm::mat4(1.0f), glm::vec3(-5.5f, 6.0f, -27.30f)); 
        model = glm::scale(model, glm::vec3(finalWL, finalHL, 0.1f)); 
        museumShader.setMat4("model", model); 
        glDrawArrays(GL_TRIANGLES, 0, 36);

        // --- 4. FRAME LOBI DEPAN KANAN ---
        museumShader.setFloat("hasTexture", 0.0f);
        museumShader.setVec3("objectColor", ELEGANT_GOLD); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(5.5f, 6.0f, -27.4f)); 
        model = glm::scale(model, glm::vec3(4.0f, 4.0f, 0.1f)); 
        museumShader.setMat4("model", model); 
        glDrawArrays(GL_TRIANGLES, 0, 36);

        museumShader.setVec3("objectColor", ONYX_BLACK); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(5.5f, 6.0f, -27.35f)); 
        model = glm::scale(model, glm::vec3(3.6f, 3.6f, 0.1f)); 
        museumShader.setMat4("model", model); 
        glDrawArrays(GL_TRIANGLES, 0, 36);
        
        TextureInfo tInfoR2 = texFoto[pIndex++];
        float finalWR2 = fWL; float finalHR2 = fWL * (tInfoR2.height / tInfoR2.width);
        if (finalHR2 > fHL) { finalHR2 = fHL; finalWR2 = fHL * (tInfoR2.width / tInfoR2.height); }

        museumShader.setFloat("hasTexture", 1.0f); 
        museumShader.setVec3("objectColor", glm::vec3(1.0f));
        glBindTexture(GL_TEXTURE_2D, tInfoR2.id);
        model = glm::translate(glm::mat4(1.0f), glm::vec3(5.5f, 6.0f, -27.30f)); 
        model = glm::scale(model, glm::vec3(finalWR2, finalHR2, 0.1f)); 
        museumShader.setMat4("model", model); 
        glDrawArrays(GL_TRIANGLES, 0, 36);

        museumShader.setFloat("hasTexture", 0.0f); // Reset state agar tidak error ke objek berikutnya

        // ==========================================
        // --- 3. ATAP (ROOF) ---
        // ==========================================
        glBindVertexArray(tiledVAO); 
        museumShader.setFloat("hasTexture", 1.0f); museumShader.setVec3("objectColor", glm::vec3(0.95f, 0.95f, 0.95f)); 
        
        glBindTexture(GL_TEXTURE_2D, texAtapDalam);
        model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 13.85f, -11.0f)); model = glm::scale(model, glm::vec3(29.0f, 0.2f, 33.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        model = glm::translate(glm::mat4(1.0f), glm::vec3(17.25f, 9.0f, -10.0f)); model = glm::scale(model, glm::vec3(5.5f, 1.0f, 6.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(22.5f, 9.0f, -10.0f)); model = glm::scale(model, glm::vec3(5.0f, 1.0f, 20.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 

        glBindTexture(GL_TEXTURE_2D, texAtapLuar);
        model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 18.0f, 21.25f)); model = glm::scale(model, glm::vec3(29.0f, 0.2f, 32.5f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(VAO); 

        // ==========================================
        // --- 4. KARPET SULTAN ---
        // ==========================================
        museumShader.setFloat("hasTexture", 0.0f); 
        museumShader.setVec3("objectColor", DARK_BURGUNDY); 
        
        model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -0.49f, -9.0f)); model = glm::scale(model, glm::vec3(15.7f, 1.0f, 33.4f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        
        museumShader.setVec3("objectColor", ELEGANT_GOLD); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(-8.0f, -0.48f, -9.0f)); model = glm::scale(model, glm::vec3(0.3f, 1.0f, 34.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        model = glm::translate(glm::mat4(1.0f), glm::vec3(8.0f, -0.48f, -9.0f)); model = glm::scale(model, glm::vec3(0.3f, 1.0f, 34.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -0.48f, 7.85f)); model = glm::scale(model, glm::vec3(16.0f, 1.0f, 0.3f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -0.48f, -25.85f)); model = glm::scale(model, glm::vec3(16.0f, 1.0f, 0.3f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);

        // ==========================================
        // --- 5. MEJA RESEPSIONIS & NPC ---
        // ==========================================
        museumShader.setVec3("objectColor", ONYX_BLACK); model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 2.3f, 20.0f)); model = glm::scale(model, glm::vec3(5.0f, 1.6f, 1.2f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        museumShader.setVec3("objectColor", ELEGANT_GOLD); model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 3.15f, 20.0f)); model = glm::scale(model, glm::vec3(5.2f, 0.1f, 1.4f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        museumShader.setVec3("objectColor", glm::vec3(0.15f, 0.25f, 0.4f)); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 2.6f, 18.5f)); model = glm::scale(model, glm::vec3(1.2f, 1.8f, 0.6f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(-0.75f, 2.6f, 18.5f)); model = glm::scale(model, glm::vec3(0.3f, 1.7f, 0.5f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(0.75f, 2.6f, 18.5f)); model = glm::scale(model, glm::vec3(0.3f, 1.7f, 0.5f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
        museumShader.setVec3("objectColor", glm::vec3(0.9f, 0.8f, 0.7f)); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 3.85f, 18.5f)); model = glm::scale(model, glm::vec3(0.6f, 0.7f, 0.6f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 

        // ==========================================
        // --- 6. PINTU UTAMA MUSEUM ---
        // ==========================================
        glBindVertexArray(doorVAO); museumShader.setFloat("hasTexture", 1.0f); glBindTexture(GL_TEXTURE_2D, texPintu); museumShader.setVec3("objectColor", glm::vec3(1.0f, 1.0f, 1.0f));
        glm::mat4 doorModelL = glm::translate(glm::mat4(1.0f), glm::vec3(-5.0f, 5.0f, 8.0f)); doorModelL = glm::rotate(doorModelL, doorAngle, glm::vec3(0.0f, 1.0f, 0.0f)); 
        glm::mat4 doorFrameL = glm::translate(doorModelL, glm::vec3(2.5f, 0.0f, 0.0f)); doorFrameL = glm::scale(doorFrameL, glm::vec3(5.0f, 10.0f, 0.1f)); museumShader.setMat4("model", doorFrameL); glDrawArrays(GL_TRIANGLES, 0, 36);
        glm::mat4 doorModelR = glm::translate(glm::mat4(1.0f), glm::vec3(5.0f, 5.0f, 8.0f)); doorModelR = glm::rotate(doorModelR, -doorAngle, glm::vec3(0.0f, 1.0f, 0.0f)); 
        glm::mat4 doorFrameR = glm::translate(doorModelR, glm::vec3(-2.5f, 0.0f, 0.0f)); doorFrameR = glm::scale(doorFrameR, glm::vec3(5.0f, 10.0f, 0.1f)); museumShader.setMat4("model", doorFrameR); glDrawArrays(GL_TRIANGLES, 0, 36);

        glBindVertexArray(VAO); museumShader.setFloat("hasTexture", 0.0f); museumShader.setVec3("objectColor", SILVER);
        glm::mat4 handleL = glm::translate(doorModelL, glm::vec3(4.5f, -1.0f, 0.15f)); handleL = glm::scale(handleL, glm::vec3(0.08f, 1.5f, 0.08f)); museumShader.setMat4("model", handleL); glDrawArrays(GL_TRIANGLES, 0, 36);
        glm::mat4 handleR = glm::translate(doorModelR, glm::vec3(-4.5f, -1.0f, 0.15f)); handleR = glm::scale(handleR, glm::vec3(0.08f, 1.5f, 0.08f)); museumShader.setMat4("model", handleR); glDrawArrays(GL_TRIANGLES, 0, 36);

        // ==========================================
        // --- 10. 3 BANGKU OTTOMAN MUSEUM ---
        // ==========================================
        for(int b = 0; b < 3; b++) {
            glm::vec3 bPos = benchPositions[b];
            museumShader.setVec3("objectColor", ELEGANT_GOLD); 
            model = glm::translate(glm::mat4(1.0f), bPos + glm::vec3(0.0f, 0.02f, 0.0f)); model = glm::scale(model, glm::vec3(1.4f, 0.04f, 2.8f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
            
            museumShader.setVec3("objectColor", ONYX_BLACK);
            glm::vec3 legOffsets[] = { glm::vec3(-0.4f, 0.25f, -1.1f), glm::vec3(0.4f, 0.25f, -1.1f), glm::vec3(0.4f, 0.25f, 1.1f), glm::vec3(-0.4f, 0.25f, 1.1f) };
            for(int p = 0; p < 4; p++) { 
                model = glm::translate(glm::mat4(1.0f), bPos + legOffsets[p]); model = glm::scale(model, glm::vec3(0.12f, 0.5f, 0.12f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
            }
            
            museumShader.setVec3("objectColor", VELVET_RED); 
            model = glm::translate(glm::mat4(1.0f), bPos + glm::vec3(0.0f, 0.5f, 0.0f)); model = glm::scale(model, glm::vec3(1.0f, 0.15f, 2.4f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        }

        // ==========================================
        // --- PILAR MUSEUM ---
        // ==========================================
        glBindVertexArray(tiledVAO); 
        for(int i = 0; i < 10; i++) {
            float roofY = (i >= 8) ? 17.8f : 13.85f; 
            float scaleY = roofY - 1.2f; 
            float midY = 0.6f + (scaleY / 2.0f);

            museumShader.setFloat("hasTexture", 1.0f); glBindTexture(GL_TEXTURE_2D, texPilar);
            museumShader.setVec3("objectColor", glm::vec3(0.9f, 0.9f, 0.9f)); 
            model = glm::translate(glm::mat4(1.0f), pillarPositions[i] + glm::vec3(0.0f, 0.2f, 0.0f)); model = glm::scale(model, glm::vec3(1.5f, 0.4f, 1.5f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
            
            museumShader.setFloat("hasTexture", 0.0f); museumShader.setVec3("objectColor", ELEGANT_GOLD); 
            model = glm::translate(glm::mat4(1.0f), pillarPositions[i] + glm::vec3(0.0f, 0.5f, 0.0f)); model = glm::scale(model, glm::vec3(1.2f, 0.2f, 1.2f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
            
            museumShader.setFloat("hasTexture", 1.0f); glBindTexture(GL_TEXTURE_2D, texPilar); museumShader.setVec3("objectColor", glm::vec3(0.95f, 0.95f, 0.95f)); 
            model = glm::translate(glm::mat4(1.0f), pillarPositions[i] + glm::vec3(0.0f, midY, 0.0f)); model = glm::scale(model, glm::vec3(0.8f, scaleY, 0.8f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
            
            museumShader.setFloat("hasTexture", 0.0f); museumShader.setVec3("objectColor", ELEGANT_GOLD); 
            model = glm::translate(glm::mat4(1.0f), pillarPositions[i] + glm::vec3(0.0f, roofY - 0.3f, 0.0f)); model = glm::scale(model, glm::vec3(1.2f, 0.2f, 1.2f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
            
            museumShader.setFloat("hasTexture", 1.0f); glBindTexture(GL_TEXTURE_2D, texPilar); museumShader.setVec3("objectColor", glm::vec3(0.9f, 0.9f, 0.9f)); 
            model = glm::translate(glm::mat4(1.0f), pillarPositions[i] + glm::vec3(0.0f, roofY, 0.0f)); model = glm::scale(model, glm::vec3(1.5f, 0.4f, 1.5f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
        }
        museumShader.setFloat("hasTexture", 0.0f); 
        glBindVertexArray(VAO);

        // ==========================================
        // --- 9. 6 ARTEFAK BARU ---
        // ==========================================
        for(int i = 0; i < 6; i++) {
            float tX = 1.0f; 
            float tZ = (i == 5) ? 1.9f : 1.0f; 
            glm::vec3 basePos = exhibitPositions[i];
            if (i == 5) basePos.z -= 0.45f; 
            
            museumShader.setVec3("objectColor", ELEGANT_GOLD); model = glm::translate(glm::mat4(1.0f), basePos + glm::vec3(0.0f, 0.05f, 0.0f)); model = glm::scale(model, glm::vec3(1.9f * tX, 0.1f, 1.9f * tZ)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
            museumShader.setVec3("objectColor", ONYX_BLACK); model = glm::translate(glm::mat4(1.0f), basePos + glm::vec3(0.0f, 0.15f, 0.0f)); model = glm::scale(model, glm::vec3(1.7f * tX, 0.1f, 1.7f * tZ)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);

            glBindVertexArray(tiledVAO); museumShader.setFloat("hasTexture", 1.0f); glBindTexture(GL_TEXTURE_2D, texTembok); museumShader.setVec3("objectColor", glm::vec3(0.9f)); 
            model = glm::translate(glm::mat4(1.0f), basePos + glm::vec3(0.0f, 0.6f, 0.0f)); model = glm::scale(model, glm::vec3(1.4f * tX, 0.8f, 1.4f * tZ)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
            museumShader.setFloat("hasTexture", 0.0f); glBindVertexArray(VAO);

            museumShader.setVec3("objectColor", ONYX_BLACK); model = glm::translate(glm::mat4(1.0f), basePos + glm::vec3(0.0f, 1.025f, 0.0f)); model = glm::scale(model, glm::vec3(1.6f * tX, 0.05f, 1.6f * tZ)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
            museumShader.setVec3("objectColor", ELEGANT_GOLD); model = glm::translate(glm::mat4(1.0f), basePos + glm::vec3(0.0f, 1.075f, 0.0f)); model = glm::scale(model, glm::vec3(1.5f * tX, 0.05f, 1.5f * tZ)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
            
            museumShader.setVec3("objectColor", ELEGANT_GOLD); 
            glm::mat4 standBase = glm::mat4(1.0f);
            if (i < 3) { standBase = glm::translate(standBase, basePos + glm::vec3(1.1f * tX, 0.16f, 0.0f)); } else { standBase = glm::translate(standBase, basePos + glm::vec3(-1.1f * tX, 0.16f, 0.0f)); }
            standBase = glm::scale(standBase, glm::vec3(0.4f, 0.02f, 0.15f)); museumShader.setMat4("model", standBase); glDrawArrays(GL_TRIANGLES, 0, 36);

            glm::mat4 pole1 = glm::mat4(1.0f);
            if (i < 3) { pole1 = glm::translate(pole1, basePos + glm::vec3(1.1f * tX, 0.35f, 0.05f)); } else { pole1 = glm::translate(pole1, basePos + glm::vec3(-1.1f * tX, 0.35f, 0.05f)); }
            pole1 = glm::scale(pole1, glm::vec3(0.02f, 0.4f, 0.02f)); museumShader.setMat4("model", pole1); glDrawArrays(GL_TRIANGLES, 0, 36);

            glm::mat4 pole2 = glm::mat4(1.0f);
            if (i < 3) { pole2 = glm::translate(pole2, basePos + glm::vec3(1.1f * tX, 0.35f, -0.05f)); } else { pole2 = glm::translate(pole2, basePos + glm::vec3(-1.1f * tX, 0.35f, -0.05f)); }
            pole2 = glm::scale(pole2, glm::vec3(0.02f, 0.4f, 0.02f)); museumShader.setMat4("model", pole2); glDrawArrays(GL_TRIANGLES, 0, 36);

            museumShader.setVec3("objectColor", glm::vec3(0.45f, 0.25f, 0.15f)); model = glm::mat4(1.0f);
            if (i < 3) { model = glm::translate(model, basePos + glm::vec3(1.1f * tX, 0.55f, 0.0f)); model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f)); } 
            else { model = glm::translate(model, basePos + glm::vec3(-1.1f * tX, 0.55f, 0.0f)); model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f)); }
            model = glm::rotate(model, glm::radians(-30.0f), glm::vec3(1.0f, 0.0f, 0.0f)); model = glm::scale(model, glm::vec3(0.8f, 0.6f, 0.05f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
            
            museumShader.setFloat("hasTexture", 1.0f); museumShader.setFloat("hasSpecular", 1.0f); museumShader.setVec3("objectColor", glm::vec3(1.0f, 1.0f, 1.0f));
            glm::mat4 artModel = glm::translate(glm::mat4(1.0f), exhibitPositions[i] + glm::vec3(0.0f, 1.15f, 0.0f)); 
            if (i < 3) { artModel = glm::rotate(artModel, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f)); } else { artModel = glm::rotate(artModel, glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f)); }

            if (i == 0) { 
                glm::mat4 specificModel = glm::translate(artModel, glm::vec3(0.0f, 0.35f, 0.0f)); specificModel = glm::rotate(specificModel, glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f)); specificModel = glm::scale(specificModel, glm::vec3(0.05f)); museumShader.setMat4("model", specificModel); enigmaModel.Draw(museumShader);
            } else if (i == 1) { 
                glm::mat4 specificModel = glm::translate(artModel, glm::vec3(-0.02f, 0.0f, 0.0f)); specificModel = glm::scale(specificModel, glm::vec3(0.1f)); museumShader.setMat4("model", specificModel); typewriterModel.Draw(museumShader); 
            } else if (i == 2) { 
                glm::mat4 specificModel = glm::translate(artModel, glm::vec3(0.0f, 0.02f, 0.0f)); specificModel = glm::rotate(specificModel, glm::radians(0.0f), glm::vec3(1.0f, 0.0f, 0.0f)); specificModel = glm::scale(specificModel, glm::vec3(0.15f)); museumShader.setMat4("model", specificModel); floppyModel.Draw(museumShader);
            } else if (i == 3) { 
                glm::mat4 specificModel = glm::translate(artModel, glm::vec3(0.2f, -0.02f, 0.0f)); specificModel = glm::scale(specificModel, glm::vec3(0.002f)); museumShader.setMat4("model", specificModel); nokiaModel.Draw(museumShader); glBindVertexArray(VAO);
            } else if (i == 4) { 
                glm::mat4 specificModel = glm::translate(artModel, glm::vec3(0.0f, 0.2f, 0.0f)); specificModel = glm::rotate(specificModel, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f)); specificModel = glm::rotate(specificModel, glm::radians(-180.0f), glm::vec3(0.0f, 1.0f, 0.0f)); specificModel = glm::scale(specificModel, glm::vec3(0.02f)); museumShader.setMat4("model", specificModel); sanyoModel.Draw(museumShader); glBindVertexArray(VAO);
            } else if (i == 5) { 
                glm::mat4 specificModel = glm::translate(artModel, glm::vec3(0.0f, 0.0f, 0.1f)); specificModel = glm::scale(specificModel, glm::vec3(0.2f)); museumShader.setMat4("model", specificModel); atariModel.Draw(museumShader); glBindVertexArray(VAO);
            }
            museumShader.setFloat("hasTexture", 0.0f); glBindVertexArray(VAO); 
        }

        // ==========================================
        // --- 11. PEDESTAL & 3 MODEL UTAMA VIP ---
        // ==========================================
        glm::vec3 pedColor1 = ELEGANT_GOLD, pedColor2 = ONYX_BLACK;
        museumShader.setVec3("objectColor", pedColor1); model = glm::translate(glm::mat4(1.0f), mainframePos + glm::vec3(0.0f, 0.05f, 0.0f)); model = glm::scale(model, glm::vec3(7.2f, 0.1f, 5.2f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        museumShader.setVec3("objectColor", pedColor2); model = glm::translate(glm::mat4(1.0f), mainframePos + glm::vec3(0.0f, 0.25f, 0.0f)); model = glm::scale(model, glm::vec3(7.0f, 0.3f, 5.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        museumShader.setVec3("objectColor", pedColor1); model = glm::translate(glm::mat4(1.0f), mainframePos + glm::vec3(0.0f, 0.45f, 0.0f)); model = glm::scale(model, glm::vec3(6.8f, 0.1f, 4.8f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        museumShader.setVec3("objectColor", pedColor1); model = glm::translate(glm::mat4(1.0f), mainframePos + glm::vec3(0.0f, 0.05f, 3.5f)); model = glm::scale(model, glm::vec3(0.5f, 0.1f, 0.5f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        museumShader.setVec3("objectColor", pedColor2); model = glm::translate(glm::mat4(1.0f), mainframePos + glm::vec3(0.0f, 0.1f, 3.5f)); model = glm::scale(model, glm::vec3(0.4f, 0.05f, 0.4f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        museumShader.setVec3("objectColor", pedColor2); model = glm::translate(glm::mat4(1.0f), mainframePos + glm::vec3(0.0f, 0.6f, 3.5f)); model = glm::scale(model, glm::vec3(0.15f, 1.2f, 0.15f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        museumShader.setVec3("objectColor", pedColor1); model = glm::translate(glm::mat4(1.0f), mainframePos + glm::vec3(0.0f, 1.2f, 3.6f)); model = glm::rotate(model, glm::radians(-30.0f), glm::vec3(1.0f, 0.0f, 0.0f)); model = glm::scale(model, glm::vec3(2.5f, 0.5f, 0.05f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);

        glm::vec3 mPos = glm::vec3(-5.5f, 0.0f, -22.5f);
        museumShader.setVec3("objectColor", pedColor1); model = glm::translate(glm::mat4(1.0f), mPos + glm::vec3(0.0f, 0.1f, 0.0f)); model = glm::scale(model, glm::vec3(2.6f, 0.2f, 2.6f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        museumShader.setVec3("objectColor", pedColor2); model = glm::translate(glm::mat4(1.0f), mPos + glm::vec3(0.0f, 0.2f, 0.0f)); model = glm::scale(model, glm::vec3(2.5f, 1.3f, 2.5f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        museumShader.setVec3("objectColor", pedColor1); model = glm::translate(glm::mat4(1.0f), mPos + glm::vec3(0.0f, 0.8f, 0.0f)); model = glm::scale(model, glm::vec3(2.6f, 0.1f, 2.6f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        museumShader.setVec3("objectColor", pedColor1); model = glm::translate(glm::mat4(1.0f), mPos + glm::vec3(0.0f, 0.05f, 1.7f)); model = glm::scale(model, glm::vec3(0.4f, 0.1f, 0.4f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        museumShader.setVec3("objectColor", pedColor2); model = glm::translate(glm::mat4(1.0f), mPos + glm::vec3(0.0f, 0.1f, 1.7f)); model = glm::scale(model, glm::vec3(0.3f, 0.05f, 0.3f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        museumShader.setVec3("objectColor", pedColor2); model = glm::translate(glm::mat4(1.0f), mPos + glm::vec3(0.0f, 0.6f, 1.7f)); model = glm::scale(model, glm::vec3(0.1f, 1.2f, 0.1f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        museumShader.setVec3("objectColor", pedColor1); model = glm::translate(glm::mat4(1.0f), mPos + glm::vec3(0.0f, 1.2f, 1.8f)); model = glm::rotate(model, glm::radians(-30.0f), glm::vec3(1.0f, 0.0f, 0.0f)); model = glm::scale(model, glm::vec3(2.5f, 0.5f, 0.05f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);

        glm::vec3 cPos = glm::vec3(5.5f, 0.0f, -22.5f);
        museumShader.setVec3("objectColor", pedColor1); model = glm::translate(glm::mat4(1.0f), cPos + glm::vec3(0.0f, 0.1f, 0.0f)); model = glm::scale(model, glm::vec3(3.6f, 0.2f, 2.6f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        museumShader.setVec3("objectColor", pedColor2); model = glm::translate(glm::mat4(1.0f), cPos + glm::vec3(0.0f, 0.2f, 0.0f)); model = glm::scale(model, glm::vec3(3.5f, 1.3f, 2.5f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        museumShader.setVec3("objectColor", pedColor1); model = glm::translate(glm::mat4(1.0f), cPos + glm::vec3(0.0f, 0.8f, 0.0f)); model = glm::scale(model, glm::vec3(3.6f, 0.1f, 2.6f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        museumShader.setVec3("objectColor", pedColor1); model = glm::translate(glm::mat4(1.0f), cPos + glm::vec3(0.0f, 0.05f, 1.7f)); model = glm::scale(model, glm::vec3(0.4f, 0.1f, 0.4f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        museumShader.setVec3("objectColor", pedColor2); model = glm::translate(glm::mat4(1.0f), cPos + glm::vec3(0.0f, 0.1f, 1.7f)); model = glm::scale(model, glm::vec3(0.3f, 0.05f, 0.3f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        museumShader.setVec3("objectColor", pedColor2); model = glm::translate(glm::mat4(1.0f), cPos + glm::vec3(0.0f, 0.6f, 1.7f)); model = glm::scale(model, glm::vec3(0.1f, 1.2f, 0.1f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        museumShader.setVec3("objectColor", pedColor1); model = glm::translate(glm::mat4(1.0f), cPos + glm::vec3(0.0f, 1.2f, 1.8f)); model = glm::rotate(model, glm::radians(-30.0f), glm::vec3(1.0f, 0.0f, 0.0f)); model = glm::scale(model, glm::vec3(2.5f, 0.5f, 0.05f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);

        museumShader.setFloat("hasTexture", 1.0f); museumShader.setFloat("hasSpecular", 1.0f); museumShader.setVec3("objectColor", glm::vec3(1.0f, 1.0f, 1.0f)); 
        glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D, ibmTexture); museumShader.setInt("material.diffuse", 0); 
        model = glm::translate(glm::mat4(1.0f), mainframePos + glm::vec3(0.0f, 0.1f, 0.0f)); model = glm::scale(model, glm::vec3(0.045f, 0.045f, 0.045f)); museumShader.setMat4("model", model); mainframeModel.Draw(museumShader); glBindVertexArray(VAO);
        glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D, macTexture); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(-5.0f, 0.85f, -22.5f)); model = glm::scale(model, glm::vec3(3.0f, 3.0f, 3.0f)); museumShader.setMat4("model", model); macModel.Draw(museumShader); glBindVertexArray(VAO);
        museumShader.setFloat("hasTexture", 1.0f); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(5.5f, 0.85f, -22.5f)); model = glm::scale(model, glm::vec3(0.3f, 0.3f, 0.3f)); museumShader.setMat4("model", model); commodoreModel.Draw(museumShader); glBindVertexArray(VAO);

        // --- RENDER TEKS 3D ---
        glUseProgram(text3DShaderID); 
        glUniformMatrix4fv(glGetUniformLocation(text3DShaderID, "projection"), 1, GL_FALSE, glm::value_ptr(projection)); glUniformMatrix4fv(glGetUniformLocation(text3DShaderID, "view"), 1, GL_FALSE, glm::value_ptr(view));
        
        glm::mat4 textModel; 
        glm::vec3 textEngraveColor = glm::vec3(0.05f, 0.05f, 0.05f); 
        
        textModel = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 2.7f, 20.61f)); textModel = glm::scale(textModel, glm::vec3(0.007f)); RenderText3D(text3DShaderID, CharactersBold, "INFORMATION", textModel, ELEGANT_GOLD);
        
        textModel = glm::translate(glm::mat4(1.0f), mainframePos + glm::vec3(0.0f, 1.2f, 3.6f)); textModel = glm::rotate(textModel, glm::radians(-30.0f), glm::vec3(1.0f, 0.0f, 0.0f)); textModel = glm::translate(textModel, glm::vec3(0.0f, -0.05f, 0.035f)); textModel = glm::scale(textModel, glm::vec3(0.0040f)); RenderText3D(text3DShaderID, CharactersBold, "IBM 1401", textModel, textEngraveColor);
        textModel = glm::translate(glm::mat4(1.0f), glm::vec3(-5.5f, 1.2f, -20.7f)); textModel = glm::rotate(textModel, glm::radians(-30.0f), glm::vec3(1.0f, 0.0f, 0.0f)); textModel = glm::translate(textModel, glm::vec3(0.0f, -0.02f, 0.035f)); textModel = glm::scale(textModel, glm::vec3(0.0040f)); RenderText3D(text3DShaderID, CharactersBold, "APPLE MACINTOSH", textModel, textEngraveColor);
        textModel = glm::translate(glm::mat4(1.0f), glm::vec3(5.5f, 1.2f, -20.7f)); textModel = glm::rotate(textModel, glm::radians(-30.0f), glm::vec3(1.0f, 0.0f, 0.0f)); textModel = glm::translate(textModel, glm::vec3(0.0f, -0.02f, 0.035f)); textModel = glm::scale(textModel, glm::vec3(0.0040f)); RenderText3D(text3DShaderID, CharactersBold, "COMMODORE 64", textModel, textEngraveColor);
        
        // --- KACA KABINET & CERMIN BESAR RESTROOM ---
        glDepthMask(GL_FALSE); 
        museumShader.use(); 
        museumShader.setFloat("hasTexture", 0.0f); 
        museumShader.setFloat("hasSpecular", 1.0f); 
        museumShader.setFloat("material.shininess", 256.0f); 
        museumShader.setFloat("alpha", 0.2f); 
        museumShader.setVec3("objectColor", GLASS_BLUE); 
        
        model = glm::translate(glm::mat4(1.0f), mainframePos + glm::vec3(0.0f, 2.5f, 0.0f)); model = glm::scale(model, glm::vec3(6.5f, 4.0f, 4.5f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        model = glm::translate(glm::mat4(1.0f), glm::vec3(-4.5f, 1.8f, -22.5f)); model = glm::scale(model, glm::vec3(2.5f, 2.0f, 2.5f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        model = glm::translate(glm::mat4(1.0f), glm::vec3(4.5f, 1.8f, -22.5f)); model = glm::scale(model, glm::vec3(2.5f, 2.0f, 2.5f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        
        museumShader.setFloat("alpha", 0.15f); 
        for(int i = 0; i < 6; i++) {
            float tX = 1.0f; 
            float tZ = (i == 5) ? 1.9f : 1.0f; 
            glm::vec3 basePos = exhibitPositions[i];
            if (i == 5) basePos.z -= 0.45f;

            model = glm::translate(glm::mat4(1.0f), basePos + glm::vec3(0.0f, 1.5f, 0.0f)); 
            model = glm::scale(model, glm::vec3(1.35f * tX, 0.9f, 1.35f * tZ)); 
            museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36);
        }

        // Cermin Super Lebar di Restroom T-Junction
        museumShader.setFloat("alpha", 0.6f); 
        model = glm::translate(glm::mat4(1.0f), glm::vec3(24.95f, 4.5f, -10.0f)); model = glm::scale(model, glm::vec3(0.1f, 4.0f, 8.0f)); museumShader.setMat4("model", model); glDrawArrays(GL_TRIANGLES, 0, 36); 
        
        glDepthMask(GL_TRUE); 

        // ==========================================
        // --- 13. UI VISUAL NOVEL AESTHETIC ---
        // ==========================================
        if (nearExhibit != -1) {
            glDisable(GL_DEPTH_TEST); glm::mat4 orthoProj = glm::ortho(0.0f, (float)SCR_WIDTH, 0.0f, (float)SCR_HEIGHT);
            
            std::string promptName = "";
            if(nearExhibit == 0) promptName = "IBM 1401";
            else if(nearExhibit == 1) promptName = "MACINTOSH";
            else if(nearExhibit == 2) promptName = "COMMODORE 64";
            else if(nearExhibit == 3) promptName = "ENIGMA";
            else if(nearExhibit == 4) promptName = "TYPEWRITER";
            else if(nearExhibit == 5) promptName = "FLOPPY DISK";
            else if(nearExhibit == 6) promptName = "NOKIA 3310";
            else if(nearExhibit == 7) promptName = "SANYO RECORDER";
            else if(nearExhibit == 8) promptName = "ATARI 2600";
            else if(nearExhibit == 9) promptName = "PETUNJUK MUSEUM";

            if (showUI) {
                std::string title = "", d1 = "", d2 = "", d3 = "", source = "";
                
                if(activeExhibit == 9) { 
                    title = "RESEPSIONIS MUSEUM"; 
                    d1 = "Selamat datang di RetroTech Virtual Exhibition, perjalanan mengarungi waktu."; 
                    d2 = "Gunakan tombol [W][A][S][D] untuk bergerak dan [Mouse] untuk melihat."; 
                    d3 = "Tekan [E] setiap menjumpai artefak untuk menyelami sejarahnya."; 
                    source = "* Nikmati tur pameran ini dan semoga harimu menyenangkan! *"; 
                } else if(activeExhibit == 0) { 
                    title = "IBM 1401 MAINFRAME"; 
                    d1 = "Komputer mainframe IBM 1401 adalah mesin komputasi tersukses di tahun 1959."; 
                    d2 = "Beroperasi dengan sistem kartu plong (punch card), mesin raksasa ini berhasil"; 
                    d3 = "mendominasi denyut nadi bisnis global dan menandai awal era komputer modern."; 
                    source = "* Sumber: Arsip Sejarah Komputasi IBM *"; 
                } else if(activeExhibit == 1) { 
                    title = "APPLE MACINTOSH"; 
                    d1 = "Dirilis pada 1984, Apple Macintosh membawa kanvas digital ke tangan masyarakat."; 
                    d2 = "Dilengkapi mouse dan antarmuka grafis (GUI), Mac mendobrak batasan kaku antara"; 
                    d3 = "mesin komputasi yang dingin dan kreativitas artistik manusia tanpa batas."; 
                    source = "* Sumber: Apple Heritage Database *"; 
                } else if(activeExhibit == 2) { 
                    title = "COMMODORE 64"; 
                    d1 = "Sang legenda 8-bit yang mengukir rekor penjualan terbanyak sejak 1982."; 
                    d2 = "Lebih dari sekadar komputer, mesin ini adalah gerbang nostalgia bagi jutaan"; 
                    d3 = "gamer dan programmer yang menjadi saksi lahirnya revolusi industri digital."; 
                    source = "* Sumber: Commodore International Records *"; 
                } else if(activeExhibit == 3) { 
                    title = "ENIGMA MACHINE (1934)"; 
                    d1 = "Mesin sandi mekanik yang menyimpan ribuan rahasia kelam Perang Dunia II."; 
                    d2 = "Di balik setiap ketukan tuts dan putaran rotornya, tersembunyi takdir bangsa,"; 
                    d3 = "hingga akhirnya enkripsi ini berhasil ditaklukkan oleh kegeniusan Alan Turing."; 
                    source = "* Sumber: Bletchley Park Historical Trust *"; 
                } else if(activeExhibit == 4) { 
                    title = "1930 TYPEWRITER"; 
                    d1 = "Sebuah instrumen klasik dan elegan yang diukir kokoh dari era 1930-an."; 
                    d2 = "Tiap ketukannya adalah saksi bisu lahirnya karya-karya sastra abadi dunia,"; 
                    d3 = "menuliskan goresan sejarah dengan tinta dan balutan mekanika yang sempurna."; 
                    source = "* Sumber: Antique Typewriter Association *"; 
                } else if(activeExhibit == 5) { 
                    title = "FLOPPY DISK (WIN 95)"; 
                    d1 = "Sebuah relikui 1.44 MB yang diwariskan dari era keemasan Windows 95."; 
                    d2 = "Ukurannya mungkin kecil, namun wujud fisiknya akan terus hidup abadi"; 
                    d3 = "sebagai simbol ikonik 'Save' yang menyelamatkan jutaan memori digital."; 
                    source = "* Sumber: Museum of Obsolete Media *"; 
                } else if(activeExhibit == 6) { 
                    title = "NOKIA 3310 (2000)"; 
                    d1 = "Ponsel legendaris sejuta umat yang dirilis ke dunia pada tahun 2000."; 
                    d2 = "Membawa fitur magis SMS dan game ikonik 'Snake' ke penjuru bumi, ia"; 
                    d3 = "dikenal dengan julukan 'Indestructible' karena daya tahan fisiknya yang abadi."; 
                    source = "* Sumber: Nokia Mobile History Archive *"; 
                } else if(activeExhibit == 7) { 
                    title = "SANYO M2511 TAPE RECORDER"; 
                    d1 = "Vintage Cassette Recorder andalan yang setia menangkap melodi masa lalu."; 
                    d2 = "Setiap putaran pita magnetiknya merekam jejak sejarah dan nostalgia,"; 
                    d3 = "menjadi pendamping tangguh sejati para jurnalis lapangan di era analog."; 
                    source = "* Sumber: Sanyo Audio Vintage Collection *"; 
                } else if(activeExhibit == 8) { 
                    title = "ATARI 2600"; 
                    d1 = "Sang raja hiburan ruang keluarga yang bertahta di akhir tahun 1970-an."; 
                    d2 = "Lewat inovasi sistem cartridge-nya, konsol ini berhasil melahirkan legenda"; 
                    d3 = "arcade seperti Pac-Man dan Space Invaders yang tak lekang oleh kejamnya waktu."; 
                    source = "* Sumber: Atari Video Game Foundation *"; 
                }
                
                float blink = (sin(glfwGetTime() * 4.0f) + 1.0f) / 2.0f;
                glm::vec3 promptColor = glm::mix(glm::vec3(0.4f), ELEGANT_GOLD, blink);

                glUseProgram(uiShaderID); glUniformMatrix4fv(glGetUniformLocation(uiShaderID, "projection"), 1, GL_FALSE, glm::value_ptr(orthoProj));
                
                RenderUIBox(uiShaderID, 50.0f, 40.0f, SCR_WIDTH - 100.0f, 250.0f, glm::vec4(ELEGANT_GOLD, 0.85f));
                RenderUIBox(uiShaderID, 52.0f, 42.0f, SCR_WIDTH - 104.0f, 246.0f, glm::vec4(0.03f, 0.03f, 0.05f, 0.98f)); 
                
                RenderUIBox(uiShaderID, 85.0f, 265.0f, 650.0f, 55.0f, glm::vec4(0.0f, 0.0f, 0.0f, 0.5f)); 
                RenderUIBox(uiShaderID, 80.0f, 270.0f, 650.0f, 55.0f, glm::vec4(ELEGANT_GOLD.x, ELEGANT_GOLD.y, ELEGANT_GOLD.z, 1.0f));
                
                glUseProgram(textShaderID); glUniformMatrix4fv(glGetUniformLocation(textShaderID, "projection"), 1, GL_FALSE, glm::value_ptr(orthoProj));
                RenderText(textShaderID, CharactersBold, title, 100.0f, 285.0f, 0.55f, ONYX_BLACK); 
                
                RenderText(textShaderID, CharactersCambria, d1, 90.0f, 215.0f, 0.55f, PORCELAIN_WHITE);
                RenderText(textShaderID, CharactersCambria, d2, 90.0f, 175.0f, 0.55f, PORCELAIN_WHITE);
                RenderText(textShaderID, CharactersCambria, d3, 90.0f, 135.0f, 0.55f, PORCELAIN_WHITE);
                
                RenderText(textShaderID, CharactersCambria, source, 90.0f, 85.0f, 0.45f, SILVER);
                
                RenderText(textShaderID, CharactersBold, "[ TEKAN 'E' UNTUK MENUTUP ARSIP ]", (SCR_WIDTH / 2.0f) - 150.0f, 60.0f, 0.35f, promptColor);
            } else {
                std::string defaultPrompt = "Tekan [E] melihat info " + promptName;
                
                glUseProgram(uiShaderID); glUniformMatrix4fv(glGetUniformLocation(uiShaderID, "projection"), 1, GL_FALSE, glm::value_ptr(orthoProj));
                RenderUIBox(uiShaderID, SCR_WIDTH/2.0f - 250.0f, 80.0f, 500.0f, 60.0f, glm::vec4(ELEGANT_GOLD, 0.7f));
                RenderUIBox(uiShaderID, SCR_WIDTH/2.0f - 248.0f, 82.0f, 496.0f, 56.0f, glm::vec4(0.03f, 0.03f, 0.05f, 0.95f));
                
                glUseProgram(textShaderID); glUniformMatrix4fv(glGetUniformLocation(textShaderID, "projection"), 1, GL_FALSE, glm::value_ptr(orthoProj));
                RenderText(textShaderID, CharactersCambria, defaultPrompt, SCR_WIDTH/2.0f - 210.0f, 100.0f, 0.45f, ELEGANT_GOLD);
            }
            glEnable(GL_DEPTH_TEST);
        }
        glfwSwapBuffers(window); glfwPollEvents();
    }
    glDeleteVertexArrays(1, &VAO); glDeleteBuffers(1, &VBO); glfwTerminate(); return 0;
}

// ==========================================
// --- FUNGSI PENDUKUNG (TEXT & SHADER) ---
// ==========================================
unsigned int compileTextShader() { 
    const char* vShaderCode = "#version 330 core\n"
        "layout (location = 0) in vec4 vertex;\n"
        "out vec2 TexCoords;\n"
        "uniform mat4 projection;\n"
        "void main() { gl_Position = projection * vec4(vertex.xy, 0.0, 1.0); TexCoords = vertex.zw; }\n"; 
    
    const char* fShaderCode = "#version 330 core\n"
        "in vec2 TexCoords;\n"
        "out vec4 color;\n"
        "uniform sampler2D text;\n"
        "uniform vec3 textColor;\n"
        "void main() { vec4 sampled = vec4(1.0, 1.0, 1.0, texture(text, TexCoords).r); color = vec4(textColor, 1.0) * sampled; }\n"; 
        
    unsigned int vertex = glCreateShader(GL_VERTEX_SHADER); glShaderSource(vertex, 1, &vShaderCode, NULL); glCompileShader(vertex); 
    unsigned int fragment = glCreateShader(GL_FRAGMENT_SHADER); glShaderSource(fragment, 1, &fShaderCode, NULL); glCompileShader(fragment); 
    unsigned int ID = glCreateProgram(); glAttachShader(ID, vertex); glAttachShader(ID, fragment); glLinkProgram(ID); 
    glDeleteShader(vertex); glDeleteShader(fragment); 
    return ID; 
}

unsigned int compileText3DShader() { 
    const char* vShaderCode = "#version 330 core\n"
        "layout (location = 0) in vec4 vertex;\n"
        "out vec2 TexCoords;\n"
        "uniform mat4 projection;\n"
        "uniform mat4 view;\n"
        "uniform mat4 model;\n"
        "void main() { gl_Position = projection * view * model * vec4(vertex.xy, 0.0, 1.0); TexCoords = vertex.zw; }\n"; 
        
    const char* fShaderCode = "#version 330 core\n"
        "in vec2 TexCoords;\n"
        "out vec4 color;\n"
        "uniform sampler2D text;\n"
        "uniform vec3 textColor;\n"
        "void main() { \n"
        "  float a = texture(text, TexCoords).r; \n"
        "  if (a < 0.3) discard; \n"
        "  color = vec4(textColor, a); \n"
        "}\n"; 
        
    unsigned int vertex = glCreateShader(GL_VERTEX_SHADER); glShaderSource(vertex, 1, &vShaderCode, NULL); glCompileShader(vertex); 
    unsigned int fragment = glCreateShader(GL_FRAGMENT_SHADER); glShaderSource(fragment, 1, &fShaderCode, NULL); glCompileShader(fragment); 
    unsigned int ID = glCreateProgram(); glAttachShader(ID, vertex); glAttachShader(ID, fragment); glLinkProgram(ID); 
    glDeleteShader(vertex); glDeleteShader(fragment); 
    return ID; 
}

unsigned int compileUIShader() { 
    const char* vShaderCode = "#version 330 core\n"
        "layout (location = 0) in vec2 vertex;\n"
        "uniform mat4 projection;\n"
        "void main() { gl_Position = projection * vec4(vertex, 0.0, 1.0); }\n"; 
        
    const char* fShaderCode = "#version 330 core\n"
        "out vec4 FragColor;\n"
        "uniform vec4 color;\n"
        "void main() { FragColor = color; }\n"; 
        
    unsigned int vertex = glCreateShader(GL_VERTEX_SHADER); glShaderSource(vertex, 1, &vShaderCode, NULL); glCompileShader(vertex); 
    unsigned int fragment = glCreateShader(GL_FRAGMENT_SHADER); glShaderSource(fragment, 1, &fShaderCode, NULL); glCompileShader(fragment); 
    unsigned int ID = glCreateProgram(); glAttachShader(ID, vertex); glAttachShader(ID, fragment); glLinkProgram(ID); 
    glDeleteShader(vertex); glDeleteShader(fragment); 
    return ID; 
}

void loadFont(const char* fontPath, std::map<GLchar, Character>& fontMap, int fontSize) { 
    FT_Library ft; if (FT_Init_FreeType(&ft)) { std::cout << "Gagal memuat Library FreeType!" << std::endl; return; } 
    FT_Face face; if (FT_New_Face(ft, fontPath, 0, &face)) { std::cout << "Font " << fontPath << " nggak ketemu! Pakai Arial..." << std::endl; if (FT_New_Face(ft, "C:/Windows/Fonts/arial.ttf", 0, &face)) { FT_Done_FreeType(ft); return; } } 
    FT_Set_Pixel_Sizes(face, 0, fontSize); glPixelStorei(GL_UNPACK_ALIGNMENT, 1); 
    
    for (unsigned char c = 0; c < 128; c++) { 
        if (FT_Load_Char(face, c, FT_LOAD_RENDER)) continue; 
        unsigned int texture; glGenTextures(1, &texture); glBindTexture(GL_TEXTURE_2D, texture); 
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, face->glyph->bitmap.width, face->glyph->bitmap.rows, 0, GL_RED, GL_UNSIGNED_BYTE, face->glyph->bitmap.buffer); 
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE); 
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); 
        Character character = { texture, glm::ivec2(face->glyph->bitmap.width, face->glyph->bitmap.rows), glm::ivec2(face->glyph->bitmap_left, face->glyph->bitmap_top), static_cast<unsigned int>(face->glyph->advance.x) }; 
        fontMap.insert(std::pair<GLchar, Character>(c, character)); 
    } 
    glBindTexture(GL_TEXTURE_2D, 0); FT_Done_Face(face); FT_Done_FreeType(ft); glPixelStorei(GL_UNPACK_ALIGNMENT, 4); 
}

void RenderText(unsigned int shaderID, std::map<GLchar, Character>& fontMap, std::string text, float x, float y, float scale, glm::vec3 color) { 
    if (fontMap.empty()) return; glUseProgram(shaderID); glUniform3f(glGetUniformLocation(shaderID, "textColor"), color.x, color.y, color.z); glActiveTexture(GL_TEXTURE0); glBindVertexArray(textVAO); 
    
    for (auto c = text.begin(); c != text.end(); c++) { 
        Character ch = fontMap[*c]; 
        float xpos = x + ch.Bearing.x * scale; 
        float ypos = y - (ch.Size.y - ch.Bearing.y) * scale; 
        float w = ch.Size.x * scale; 
        float h = ch.Size.y * scale; 
        
        float vertices[6][4] = { 
            { xpos, ypos + h, 0.0f, 0.0f }, 
            { xpos, ypos, 0.0f, 1.0f }, 
            { xpos + w, ypos, 1.0f, 1.0f }, 
            { xpos, ypos + h, 0.0f, 0.0f }, 
            { xpos + w, ypos, 1.0f, 1.0f }, 
            { xpos + w, ypos + h, 1.0f, 0.0f } 
        }; 
        glBindTexture(GL_TEXTURE_2D, ch.TextureID); glBindBuffer(GL_ARRAY_BUFFER, textVBO); glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices); glDrawArrays(GL_TRIANGLES, 0, 6); 
        x += (ch.Advance >> 6) * scale; 
    } 
    glBindVertexArray(0); glBindTexture(GL_TEXTURE_2D, 0); 
}

void RenderText3D(unsigned int shaderID, std::map<GLchar, Character>& fontMap, std::string text, glm::mat4 model, glm::vec3 color) { 
    if (fontMap.empty()) return; glUseProgram(shaderID); glUniform3f(glGetUniformLocation(shaderID, "textColor"), color.x, color.y, color.z); glUniformMatrix4fv(glGetUniformLocation(shaderID, "model"), 1, GL_FALSE, glm::value_ptr(model)); glActiveTexture(GL_TEXTURE0); glBindVertexArray(textVAO); 
    
    float textWidth = 0.0f; for (auto c = text.begin(); c != text.end(); c++) textWidth += (fontMap[*c].Advance >> 6); float x = -textWidth / 2.0f; 
    
    for (auto c = text.begin(); c != text.end(); c++) { 
        Character ch = fontMap[*c]; 
        float xpos = x + ch.Bearing.x; 
        float ypos = -ch.Size.y / 2.0f; 
        float w = ch.Size.x; 
        float h = ch.Size.y; 
        
        float vertices[6][4] = { 
            { xpos, ypos + h, 0.0f, 0.0f }, 
            { xpos, ypos, 0.0f, 1.0f }, 
            { xpos + w, ypos, 1.0f, 1.0f }, 
            { xpos, ypos + h, 0.0f, 0.0f }, 
            { xpos + w, ypos, 1.0f, 1.0f }, 
            { xpos + w, ypos + h, 1.0f, 0.0f } 
        }; 
        glBindTexture(GL_TEXTURE_2D, ch.TextureID); glBindBuffer(GL_ARRAY_BUFFER, textVBO); glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices); glDrawArrays(GL_TRIANGLES, 0, 6); 
        x += (ch.Advance >> 6); 
    } 
    glBindVertexArray(0); glBindTexture(GL_TEXTURE_2D, 0); 
}

void RenderUIBox(unsigned int shaderID, float x, float y, float w, float h, glm::vec4 color) { 
    glUseProgram(shaderID); glUniform4f(glGetUniformLocation(shaderID, "color"), color.r, color.g, color.b, color.a); 
    float vertices[6][2] = { 
        { x, y + h }, 
        { x, y }, 
        { x + w, y }, 
        { x, y + h }, 
        { x + w, y }, 
        { x + w, y + h } 
    }; 
    glBindVertexArray(uiVAO); glBindBuffer(GL_ARRAY_BUFFER, uiVBO); glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices); glDrawArrays(GL_TRIANGLES, 0, 6); glBindVertexArray(0); 
}

void processInput(GLFWwindow *window) { 
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(window, true); 
    glm::vec3 oldPos = camera.Position; 
    
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) camera.ProcessKeyboard(FORWARD, deltaTime); 
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) camera.ProcessKeyboard(BACKWARD, deltaTime); 
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) camera.ProcessKeyboard(LEFT, deltaTime); 
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) camera.ProcessKeyboard(RIGHT, deltaTime); 
    
    glm::vec3 newPos = camera.Position; 
    camera.Position = oldPos; 
    
    camera.Position.x = newPos.x; 
    if (checkCollision(camera.Position)) camera.Position.x = oldPos.x; 
    
    camera.Position.z = newPos.z; 
    if (checkCollision(camera.Position)) camera.Position.z = oldPos.z; 
}

bool checkCollision(glm::vec3 pos) {
    float pad = 0.5f; 
    
    // Batas Luar Main Hall
    if (pos.x < -13.5f + pad) return true; 
    if (pos.z > 37.5f - pad) return true;  
    if (pos.z < -27.5f + pad) return true; 
    
    // Pintu Utama Museum
    if (pos.z > 7.5f && pos.z < 8.5f) {
        if (pos.x < -5.0f + pad || pos.x > 5.0f - pad) return true; 
        if (doorAngle < glm::radians(50.0f)) return true; 
    }

    // AREA RESTROOM KANAN (Airtight Collision)
    if (pos.x > 13.5f - pad) {
        // Lorong masuk (X antara 13.5 dan 20.0)
        if (pos.x <= 20.0f - pad) {
            if (pos.z > -7.0f - pad || pos.z < -13.0f + pad) return true; // Mentok tembok lorong utara/selatan
        }
        // T-Junction (X > 20.0)
        else {
            if (pos.x > 25.0f - pad) return true; // Mentok tembok belakang cermin
            if (pos.z > 0.0f - pad) return true;  // Mentok lorong MEN
            if (pos.z < -20.0f + pad) return true; // Mentok lorong WOMEN
        }
    }

    // Tabrakan dengan Barang Pameran
    for(int i=0; i<6; i++) {
        float padX = (i == 5) ? (1.5f + pad) : (0.9f + pad);
        float padZ = (i == 5) ? (1.2f + pad) : (0.9f + pad);
        if (abs(pos.x - exhibitPositions[i].x) < padX && abs(pos.z - exhibitPositions[i].z) < padZ) return true;
    }
    
    if (abs(pos.x - mainframePos.x) < (3.25f + pad) && abs(pos.z - mainframePos.z) < (2.25f + pad)) return true;
    if (abs(pos.x - -4.5f) < (1.25f + pad) && abs(pos.z - -22.5f) < (1.25f + pad)) return true;
    if (abs(pos.x - 4.5f) < (1.25f + pad) && abs(pos.z - -22.5f) < (1.25f + pad)) return true;

    for(int i=0; i<10; i++) if (abs(pos.x - pillarPositions[i].x) < (0.7f + pad) && abs(pos.z - pillarPositions[i].z) < (0.7f + pad)) return true;

    for(int b=0; b<3; b++) if (abs(pos.x - benchPositions[b].x) < (0.4f + pad) && abs(pos.z - benchPositions[b].z) < (1.9f + pad)) return true;
    
    if (abs(pos.x) < (2.5f + pad) && abs(pos.z - 20.0f) < (0.6f + pad)) return true;

    return false;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) { glViewport(0, 0, width, height); }
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn) { 
    float xpos = static_cast<float>(xposIn), ypos = static_cast<float>(yposIn); 
    if (firstMouse) { lastX = xpos; lastY = ypos; firstMouse = false; } 
    camera.ProcessMouseMovement(xpos - lastX, lastY - ypos); 
    lastX = xpos; lastY = ypos; 
}
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) { camera.ProcessMouseScroll(static_cast<float>(yoffset)); }

unsigned int loadTexture(const char *path) {
    unsigned int textureID = 0;
    int width, height, nrComponents;
    unsigned char *data = stbi_load(path, &width, &height, &nrComponents, 0);
    if (data) {
        glGenTextures(1, &textureID);
        GLenum format = (nrComponents == 1) ? GL_RED : (nrComponents == 3) ? GL_RGB : GL_RGBA;
        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        stbi_image_free(data);
        return textureID;
    } else {
        std::cout << "Peringatan: Gagal memuat tekstur di path '" << path << "'" << std::endl;
        return 0;
    }
}

// Fungsi Load Paling Aman Sedunia (Auto Cari di 2 Folder + Auto Fallback)
TextureInfo loadFotoSafe(std::string filename, unsigned int fallback) {
    TextureInfo texInfo;
    texInfo.id = fallback;
    texInfo.width = 1.0f; // Default ratio kotak jika gagal
    texInfo.height = 1.0f;

    int width, height, nrComponents;
    
    // 1. Coba cari di folder luar
    std::string path1 = "C:/Museum - Copy/" + filename;
    unsigned char *data = stbi_load(path1.c_str(), &width, &height, &nrComponents, 0);
    
    // 2. Kalau gagal, coba cari di dalam src
    if (!data) {
        std::string path2 = "C:/Museum - Copy/src/" + filename;
        data = stbi_load(path2.c_str(), &width, &height, &nrComponents, 0);
    }
    
    // 3. Kalau ketemu, muat jadi tekstur dan simpan resolusinya
    if (data) {
        glGenTextures(1, &texInfo.id);
        GLenum format = (nrComponents == 1) ? GL_RED : (nrComponents == 3) ? GL_RGB : GL_RGBA;
        glBindTexture(GL_TEXTURE_2D, texInfo.id);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        stbi_image_free(data);
        
        texInfo.width = static_cast<float>(width);
        texInfo.height = static_cast<float>(height);
    } else {
        std::cout << "Peringatan: Gagal memuat foto: " << filename << " Menggunakan warna putih agar aman dari Crash." << std::endl;
    }
    
    return texInfo;
}