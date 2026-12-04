#include "logger/Logger.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/mat4x4.hpp>

#include "engine/files/FileReader.h"
#include "engine/files/png/Inflater.h"
#include "engine/render/Shaders.h"
#include "engine/render/Tessellator.h"
#include "engine/render/Textures.h"
#include "game/player/Player.h"
#include "game/blocks/Block.h"
#include "game/player/Keys.h"
#include "game/world/World.h"
#include "game/world/WorldRenderer.h"
#include "glm/fwd.hpp"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "util/Util.h"

#include <filesystem>

static float WINDOW_WIDTH = 800.0F;
static float WINDOW_HEIGHT = 600.0F;

static float GAME_SCALE = 40;

static GLFWwindow* window;
static World* world = nullptr;
static WorldRenderer* worldRenderer = nullptr;
static Player* player = nullptr;

static void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
    WINDOW_WIDTH = width;
    WINDOW_HEIGHT = height;
}

static bool init()
{
    Logger::init();

    Logger::info("Starting Flatcraft");
    Logger::info("Initializing Window");

    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Flatcraft", nullptr, nullptr);

    if (window == nullptr)
    {
        Logger::error("Failed to create GLFW window.");
        return false;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        Logger::error("Failed to initialize GLAD.");
        return false;
    }

    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    int xPos, yPos, mWidth, mHeight;
    glfwGetMonitorWorkarea(glfwGetPrimaryMonitor(), &xPos, &yPos, &mWidth, &mHeight);
    glfwSetWindowPos(window, xPos + (mWidth - WINDOW_WIDTH) / 2, yPos + (mHeight - WINDOW_HEIGHT) / 2);

    glClearColor(0.3f, 0.7f, 1.0f, 0.0f);

    Shaders::initShaders();

    return true;
}

static void initGame()
{
    Logger::info("Initializing Game");

    world = new World(128, 64);
    worldRenderer = new WorldRenderer(world);
    player = new Player(world, 32.5F, 33.0F);
}

static void handleInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}

static void setupCamera()
{
    auto model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3((WINDOW_WIDTH-GAME_SCALE)/2, (WINDOW_HEIGHT-GAME_SCALE)/3, 0.0F));
    model = glm::scale(model, glm::vec3(GAME_SCALE, GAME_SCALE, GAME_SCALE));
    model = glm::translate(model, glm::vec3(-player->x, -player->y, 0.0F));

    glm::mat4 proj = glm::ortho(0.0F, WINDOW_WIDTH, 0.0F, WINDOW_HEIGHT, -100.0F, 100.0F);;

    glm::mat4 trans = proj * model;

    int transformLoc = glGetUniformLocation(Shaders::getProgram(), "transform");
    glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(trans));
}

static void tick()
{
    player->inputHandler.setKey(Keys::KEY_W, glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS);
    player->inputHandler.setKey(Keys::KEY_A, glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS);
    player->inputHandler.setKey(Keys::KEY_S, glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS);
    player->inputHandler.setKey(Keys::KEY_D, glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS);
    player->inputHandler.setKey(Keys::KEY_SPACE, glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS);
    player->inputHandler.setKey(Keys::KEY_CTRL, glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS);
    player->inputHandler.setKey(Keys::KEY_F, glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS, false, [](){player->toggleFreecam();});

    player->tick();
}

static void render()
{
    setupCamera();

    glClear(GL_COLOR_BUFFER_BIT);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    worldRenderer->render();
    player->render();

    glDisable(GL_BLEND);
}

static void destroy()
{
    Logger::info("Terminating...");
    glfwTerminate();
}

int main()
{
    if (init())
    {

        initGame();

        while (!glfwWindowShouldClose(window))
        {
            handleInput(window);

            tick();
            render();

            glfwSwapBuffers(window);
            glfwPollEvents();
        }

        destroy();
        return 0;
    }

    destroy();
    return -1;
}
