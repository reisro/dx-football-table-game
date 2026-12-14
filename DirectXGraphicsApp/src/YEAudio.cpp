#include "YEAudio.h"
#include "YEAudio.h"

YEAudio::YEAudio()
{
}

YEAudio::~YEAudio()
{
	Shutdown();
}

bool YEAudio::initialize()
{	
	YELog("YEAudio: FMOD initializaed successfully...");

	return true;
}

void YEAudio::Update()
{
	
}

void YEAudio::Shutdown()
{
	
}

bool YEAudio::LoadLoopSound(const char* soundName, const char* filename)
{
	

	return true;
}

bool YEAudio::LoadOneShotSound(const char* soundName, const char* filename)
{

	YELog("YEAudio: " + std::string(soundName));

	return true;
}

void YEAudio::UnloadSound(const char* filename)
{
	
}

void YEAudio::SetVolume(const char* soundName, float volume)
{
}