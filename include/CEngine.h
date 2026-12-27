#pragma once
#include <string>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "entities/CEntity.h"
#include "CShader.h"
#include "CInputs.h"
#include "entities/CCube.h"
#include "entities/CLight.h"
#include "entities/CModel.h"
#include <vector>

#define TYPES_OF_ENTITIES 8 //2 : directional, 3 : point, 4 : spot

class CTexture;

class CEngine {
public:
	int iENGFpsLimiter;

	//Render pipeline
	//Il faudra charger "../../../Assets/nom_texture.extension" Dans pstrENGTexturesPath seul nom_texture.extension sera stock�
	std::string strENGAssetsTexturesFolder;
	int iENGMaxNumberOfTextures;//Valeur d�pr�ci� dans la derni�re version
	std::string* pstrENGTexturesPath; //Est-ce qu'il faudrait pas mieux stocker les GLuint qui sont bind avec GlBindTexture(GL_TEXTURE_2D, texture) o� texture est un GLuint

	GLFWwindow* pwindowENGWindow;
	GLFWmonitor* pmonitorENGMonitor;
	GLuint uiENGWidth, uiENGHeight;
	int iENGScreenWidth, iENGScreenHeight;
	GLfloat pgfENGBackgroundColor[4];
	//Un �tat en mode moteur, un autre en mode jeu par exemple
	GLuint uiENGState;
	glm::vec3 vec3ENGAbsoluteEnginePosition;

	CInputs inpENGInputs;

	
	//Frames 
	double dENGPrevTime, dENGCrntTime, dENGDiffTime;
	unsigned int uiENGFpsTempCounter;
	GLfloat gfENGFpsCounter, gfENGFrameDelayMS;
	GLfloat pgfENGFpsCounterBuffer[1000]; //On aura donc les infos sur les derni�res 1000 frames
	GLfloat pgfENGFrameDelayMSBuffer[1000];
	GLuint iENGFrameNumber; //Num�ro de la frame actuelle
	
	//Entities
	int piENGNumberOfEntities[TYPES_OF_ENTITIES]; //A incr�menter et d�cr�menter en temps r�el
	unsigned int* puiENGNextFreeEntitiesIDs; //The next free id for each type of entity
	unsigned int uiENGNextFreeGlobalID;
	GLuint uiENGMaxNumberEntities;
	CEntity** ppentENGAllEntitiesList;
	CCube* pcubENGCubeEntitiesList; //A utiliser comme pour ptexENGAllTextures, un CEntity* peut etre mieux qu'un CEntity**
	CLight* pligENGLightEntitiesList;
	std::vector<CModel> modENGModels; //3D models loaded with assimp

	//Lights
	int iENGNumberDirectionalLights; int iENGNumberActiveDirectionalLights;
	int iENGNumberPointLights; /*Nombre de PointLight*/ int iENGNumberActivePointLights;//Nombre de PointLight prisent en compte dans le rendu
	int iENGNumberSpotLights; int iENGNumberActiveSpotLights;
	int* piENGDirectionalLightsID;
	int* piENGPointLightsID;
	int* piENGSpotLightsID;
	CLight* pligENGDirectionalLightsList;
	CLight* pligENGPointLightsList;
	CLight* pligENGSpotLightsList;

	//For interface
	std::map<std::string, int>mapStrIntENGNumberOfEachEntities;

	//Textures
	//List of all textures of the engine project
	GLuint uiENGNumberOfTexturesFile;
	GLuint uiENGMaxNumberOfTextures;
	CTexture* ptexENGAllTextures;

	GLuint framebuffer_texture;

	//Render
	CShader shaENGCoreShader;
	CShader shaENGLightShader;

	int iENGMaxNumberVAO;
	int iENGMaxNumberVBO;
	GLuint* puiENGVAOCubesEngine;
	GLuint* puiENGVBOCubesEngine;
	GLuint* puiENGVAODirectionalLightsEngine;
	GLuint* puiENGVBODirectionalLightsEngine;
	GLuint* puiENGVAOPointLightsEngine;
	GLuint* puiENGVBOPointLightsEngine;
	GLuint* puiENGVAOSpotLightsEngine;
	GLuint* puiENGVBOSpotLightsEngine;

	CEngine();
	~CEngine();

	//Getters & Setters
	void ENGSetFpsLimit(int limit);
	int iENGGetFpsLimit() const;
	void ENGSetNumberOfEntities(int type_of_entity, int nb_of_ent);
	void ENGIncreaseNumberOfEntities(int type_of_entity, int increase_value);
	int iENGGetNumberOfEntitiesTypeX(int type_of_entity);
	//int iENGGetActiveNumberOfEntitiesTypeX(int type_of_entity);
	//int iENGGetDisableNumberOfEntitiesTypeX(int type_of_entity);
	int iENGGetTotalNumberOfEntities();
	void ENGSetNextFreeEntityID(int type_of_entity, unsigned int next_id);
	void ENGIncrementNextFreeEntityID(int type_of_entity, int value_of_inc);
	unsigned int uiENGGetNextFreeEntityID(int type_of_entity) const;
	unsigned int uiENGGetNextFreeGlobalID() const;
	void ENGSetAssetsTexturesFolder(std::string path);
	std::string strENGGetAssetsTexturesFolder() const;
	
	//CRender* rdrENGGetRenderPipeline();

	//Engine pipeline
	void ENGStart();
	void ENGCameraUpdate();
	void ENGFrameUpdate();
	void ENGLightUpdate();
	//void ENGRender();

	void ENGChangeResolution(GLuint width, GLuint height);
	void ENGFpsCounterAndLimiter();

	//Entity related
	void ENGAddCubeEntity(CCube &cube);
	void ENGAddLightEntity(CLight &light);
	bool ENGAddModel(const std::string& path); //Returns false if the model could not be loaded
	//unsigned int* puiENGEntitiesIdInTheLODArea();

	//Textures related
	void ENGAddTextureToAllTexturesList(CTexture texture);

	//Inputs related
	//Usefull to pass difftime of the last frame to the engine's inputs
	void ENGPreUpdateInputsValues();
};

/////////////////////////// CTexture /////////////////////////

class CTexture {
public:
	GLuint guiTEXNumeroTexture;
	//unsigned char* pucTEXImage;
	int iTEXTextureWidth;
	int iTEXTextureHeight;
	int iTEXNumeroChannels;
	bool bTEXTransparent;
	std::string strTEXType; //specular ou diffuse
	std::string strTEXImagePath;
	CTexture();
	CTexture(std::string path, bool transparent);
	~CTexture();

	void TEXSetNumeroTexture(GLuint nr_tex);
	GLuint guiTEXGetNumeroTexture() const;
	void TEXSetTextureWidth(int width);
	int iTEXGetTextureWidth() const;
	void TEXSetTextureHeight(int height);
	int iTEXGetTextureHeight() const;
	void TEXSetNumeroChannels(int nr_chan);
	int iTEXGetNumeroChannels() const;
	void TEXSetTransparent(bool transparent);
	bool bTEXGetTransparent() const;

	void TEXBinding(CEngine& engine);
	
};