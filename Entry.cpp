#include "pch.h"
#include "windows.h"
#include <stdint.h>
#include <iostream>
#include <Winternl.h>
#include "Canvas.h"
#include "decryption.h"
#include "hook.h"
#include "Decryptor.h"
#include <stdlib.h>
#include <stdio.h>
#pragma comment(lib, "user32.lib")

//join discord.gg/memorium for more leaked cheats

using PostRenderHook = void(*)(uintptr_t _this, UCanvas* canvas);
PostRenderHook pRender = 0;

uintptr_t UWorldXOR;
AShooterCharacter* actor;
UWorld* UWorldClass;
UGameInstance* GameInstance;
ULocalPlayer* LocalPlayers;
ULocalPlayer* LocalPlayer;
APlayerController* MyControllers;

using namespace std;
float DegreeToRadian(float degrees) {
	return degrees * (PI / 180);
}

void DrawTextRGB(UCanvas* canvas, const wchar_t* text, float x, float y, FLinearColor color, bool CenterX = 0)
{
	canvas->K2_DrawText(text, { x, y }, { 1.1, 1.1 }, color, 0.f, { 0, 0, 0, 1 }, { 0, 0 }, CenterX, 0, bOutline, { 0, 0, 0, 1 });
}
void DrawTextRGBWithFString(UCanvas* canvas, FString text, float x, float y, FLinearColor color, bool CenterX = 0)
{
	canvas->K2_DrawText(text, { x, y }, { 1.1, 1.1 }, color, 0.f, { 0, 0, 0, 1 }, { 0, 0 }, CenterX, 0, bOutline, { 0, 0, 0, 1 });
}

void xxDrawTextRGB(UCanvas* canvas, FString text, float x, float y, FLinearColor color)
{
	canvas->K2_DrawText(text, { x, y }, { 1.1, 1.1 }, color, 0.f, { 0, 0, 0, 1 }, { 0, 0 }, 0, 0, false, { 0, 0, 0, 1 });
}
FLinearColor RGBtoFLC(float R, float G, float B)
{
	return { R / 255, G / 255, B / 255, 1 };
}

bool kekIsOff = 0; // debugging purposes ONLY solely for THAT

static FLinearColor Invisible{ 2.020f,0.050f,16.0f,5.9f };//Chams//Blue
static FLinearColor Visible{ 2.020f,0.050f,16.0f,5.9f };//Chams//Blue

static FLinearColor VisibleBox_ESPColor{ 0.0f,255.0f,0.0f,1.0f };//BoxVisible
static FLinearColor Invisible_ESPColor{ 255.0f,0.0f,0.0f,1.0f };//BoxInvisible

static FLinearColor VisibleSkeletonColor{ 0.0f,255.0f,0.0f,1.0f };//VisibleSkeletonColor
static FLinearColor InvisibleSkeletonColor{ 2.020f,0.050f,16.0f,5.9f };//VisibleSkeletonColor

static FLinearColor InvisibleSnapColor{ 2.020f,0.050f,16.0f,5.9f };
static FLinearColor VisibleSnapColor{ 0.0f,255.0f,0.0f,1.0f };

static FLinearColor Name_Color{ 2.020f,0.050f,16.0f,5.9f };
static FLinearColor healthcolors = RGBtoFLC(0, 255, 0);
static FLinearColor circlecol = { 255.0f, 255.0f, 255.0f, 1.0f };
static FLinearColor fovcolor = { 255.0f, 255.0f, 255.0f, 1.0f };
static FLinearColor crosscolor = { 255.0f, 255.0f, 255.0f, 1.0f };

static bool menu_opened = true;
static bool menu = true;

FVector2D pos = { ((float)GetSystemMetrics(SM_CXSCREEN) / 2) - 500, ((float)GetSystemMetrics(SM_CYSCREEN) / 2) - 475 };
FVector2D poss = { ((float)GetSystemMetrics(SM_CXSCREEN) / 2) - 200, ((float)GetSystemMetrics(SM_CYSCREEN) / 2) - 175 };

static bool autoaim = false;
static bool ChamsESP = false;
static bool skid_spinbot = false;
static bool Wireframe = false;
static bool WireframeGun = false;
static bool SpinBot = false;
static bool box2d = false;
static bool SpinBotBool = false;
static bool chammyteam = false;
static bool fovchanger = false;
static bool autoshoot = false;
static bool AutoFire = false;
static bool HeadCircleEsp = false;
static bool vischeckmenu = false;
static bool AgentName = false;

//WireFrame*
static bool WireFrameHand = false;

//Misc
static bool FlyHack = false;
static float PlayerDistange = 150;
static bool drawfov = false;
static bool HealthEsp = false;
static bool skiptutorial = false;

int SnapPositionint = 2;
int SnapPositionÝnt = 0;
int SnapMesh = 0;

static bool Minimap = false;
static bool weaponesp = false;
static bool RageBot = false;
static bool Watermark = true;
static bool drawcross = false;
static bool ThirdPerson = false;
static bool Visible_Check_ESP = false;
static bool skeleton = false;
static bool snaplinenz = false;
static bool enableaim = false;
static bool Silent = false;

//Misc
static float radius = 4.0f;
static float radius2 = 7.0f;
static float fovchangur = 105.0f;

//+++++++++++++++++++

//Skins
static bool EnableKnife = false;
static bool EnableGhost = false;
static bool EnableVandal = false;
static bool EnableOperator = false;
static bool EnableClassic = false;
static bool EnableSpectre = false;
static bool EnablePhantom = false;
static bool EnableSheriff = false;

int skinvandal = 0;
int skinclassic = 0;
int skinsheriff = 0;
int skinphantom = 0;
int skinspectre = 0;
int skinknife = 0;
int skinghost = 0;
int skinoperator = 0;

//++++++++++++++++++++

int KEKWNOKEY;
int BhopKey = VK_SPACE;
int RageBotKeybind;
int spinbotkeybind;
int aimbotmode = 0;
int aimbone = 0;
bool healthbar = false;

int Width = GetSystemMetrics(SM_CXSCREEN);
int Height = GetSystemMetrics(SM_CYSCREEN);

float ScreenCenterX = Width / 2;
float ScreenCenterY = Height / 2;

float fovChanger = 30.0f;//Fov Changer
float LineamountCross = 35.0f;
float LineamountCircle = 25.0f;
float LineamountFov = 35.0f;
float chamsglowvalue = 1;
float ESPThickness = 1;

bool Mesh3PModifed = false;
bool Below = false;
bool Middle = false;
bool Bottom = false;

//Configs
bool LegitCFG = false;
bool RageCFG = false;

struct FMinimalViewInfo {
	FVector Location;
	FVector Rotation;
	float FOV;
};
struct Bone {
	BYTE thing[0xCC];
	float x;
	BYTE thing2[0xC];
	float y;
	BYTE thing3[0xC];
	float z;
};
boolean in_rect(double centerX, double centerY, double radius, double x, double y) {
	return x >= centerX - radius && x <= centerX + radius &&
		y >= centerY - radius && y <= centerY + radius;
}
uintptr_t OffsetGetActorBounds;
FVector GetBoneMatrix(void* Mesh, int Idx) {
	FMatrix Matrix;
	reinterpret_cast<FMatrix* (__fastcall*)(void*, FMatrix*, int)>((uintptr_t)VALORANT::Module + Offsets::bone_matrix)(Mesh, &Matrix, Idx); // E8 ?? ?? ?? ?? 48 8B 47 30 F3 0F 10 45 ??
	return  { Matrix.WPlane.X, Matrix.WPlane.Y, Matrix.WPlane.Z };
}
FVector FindSkeleton(APlayerController* controller, void* mesh, int i)
{
	FVector2D drawtextat;
	return controller->ProjectWorldLocationToScreen(GetBoneMatrix(mesh, i), drawtextat, 0);
}

FVector get_error_angle(uint64_t actor, uint64_t firing_state_component) {
	static auto get_spread_values_fn = (float* (__fastcall*)(uint64_t, float*))(BaseAddress + Offsets::get_spread_values_fn);
	static auto get_spread_angles_fn = (void(__fastcall*)(uint64_t, FVector*, float, float, int, int, uint64_t))(BaseAddress + Offsets::get_spread_angles_fn);
	static auto get_firing_location_and_direction_fn = (void(__fastcall*)(uint64_t, FVector*, FVector*))(BaseAddress + Offsets::get_firing_location_and_direction_fn);
	static auto to_vector_and_normalize_fn = (FVector * (__fastcall*)(FVector*, FVector*))(BaseAddress + Offsets::to_vector_and_normalize_fn);
	static auto to_angle_and_normalize_fn = (FVector * (__fastcall*)(FVector*, FVector*))(BaseAddress + Offsets::to_vector_and_normalize_fn);
	static uint8_t error_values[4096] = { 0 };
	static uint8_t seed_data_snapshot[4096] = { 0 };
	static uint8_t spread_angles[4096] = { 0 };
	static uint8_t out_spread_angles[4096] = { 0 };

	if (!actor || !firing_state_component)
		return FVector(0, 0, 0);

	memset(error_values, 0, sizeof(error_values));
	memset(seed_data_snapshot, 0, sizeof(seed_data_snapshot));
	memset(spread_angles, 0, sizeof(spread_angles));
	memset(out_spread_angles, 0, sizeof(out_spread_angles));

	*(uint64_t*)(&out_spread_angles[0]) = (uint64_t)&spread_angles[0];
	*(int*)(&out_spread_angles[0] + 8) = 1;
	*(int*)(&out_spread_angles[0] + 12) = 1;

	uint64_t seed_data = Memory::ReadStub<uint64_t>(firing_state_component + 0x1A0);
	memcpy((void*)seed_data_snapshot, (void*)seed_data, sizeof(seed_data_snapshot)); //Make our own copy since we don't want to desync our own seed component

	uint64_t stability_component = Memory::ReadStub<uint64_t>(firing_state_component + 0x418);
	if (stability_component)
		get_spread_values_fn(stability_component, (float*)&error_values[0]);

	FVector Temp1, Temp2 = FVector(0, 0, 0);
	FVector PreviousFiringDirection, firingdirection = FVector(0, 0, 0);
	get_firing_location_and_direction_fn(actor, &Temp1, &PreviousFiringDirection);
	to_vector_and_normalize_fn(&PreviousFiringDirection, &Temp2);
	to_angle_and_normalize_fn(&Temp2, &Temp1);
	PreviousFiringDirection = Temp1;
	Temp1.X += *(float*)(&error_values[0] + 12); //Your recoil angle
	Temp2.Y += *(float*)(&error_values[0] + 16);
	to_vector_and_normalize_fn(&Temp1, &firingdirection);
	float error_degrees = *(float*)(&error_values[0] + 8) + *(float*)(&error_values[0] + 4);
	float error_power = *(float*)(firing_state_component + 0x3F8);
	int error_retries = *(int*)(firing_state_component + 0x3FC);
	get_spread_angles_fn(((uint64_t)&seed_data_snapshot[0]) + 0xE8, &firingdirection, error_degrees, error_power, error_retries, 1, (uint64_t)&out_spread_angles[0]);

	FVector spread_vector = *(FVector*)(&spread_angles[0]);
	to_angle_and_normalize_fn(&spread_vector, &firingdirection);

	return firingdirection - PreviousFiringDirection; //Get the difference. Now subtract it against your aimbot!
}

void DrawSkeletonBot(APlayerController* controller, UCanvas* Canvas, void* mesh, FLinearColor cColor, float kalinlik = ESPThickness)
{

	FVector vHipOut = FindSkeleton(controller, mesh, 3);

	FVector vHeadBoneOut = FindSkeleton(controller, mesh, 8);
	FVector vNeckOut = FindSkeleton(controller, mesh, 7);

	FVector vUpperArmLeftOut = FindSkeleton(controller, mesh, 11);
	FVector vLeftHandOut = FindSkeleton(controller, mesh, 12);
	FVector vLeftHandOut1 = FindSkeleton(controller, mesh, 13);

	FVector vUpperArmRightOut = FindSkeleton(controller, mesh, 36);
	FVector vRightHandOut = FindSkeleton(controller, mesh, 37);
	FVector vRightHandOut1 = FindSkeleton(controller, mesh, 38);

	FVector vLeftThighOut = FindSkeleton(controller, mesh, 63);
	FVector vLeftCalfOut = FindSkeleton(controller, mesh, 65);
	FVector vLeftFootOut = FindSkeleton(controller, mesh, 69);

	FVector vRightThighOut = FindSkeleton(controller, mesh, 77);
	FVector vRightCalfOut = FindSkeleton(controller, mesh, 79);
	FVector vRightFootOut = FindSkeleton(controller, mesh, 83);
	{

		Canvas->K2_DrawLine({ vNeckOut.X, vNeckOut.Y }, { vHeadBoneOut.X, vHeadBoneOut.Y }, kalinlik, cColor);
		Canvas->K2_DrawLine({ vHipOut.X, vHipOut.Y }, { vNeckOut.X, vNeckOut.Y }, kalinlik, cColor);
		Canvas->K2_DrawLine({ vUpperArmLeftOut.X, vUpperArmLeftOut.Y }, { vNeckOut.X, vNeckOut.Y }, kalinlik, cColor);
		Canvas->K2_DrawLine({ vUpperArmRightOut.X, vUpperArmRightOut.Y }, { vNeckOut.X, vNeckOut.Y }, kalinlik, cColor);
		Canvas->K2_DrawLine({ vLeftHandOut.X, vLeftHandOut.Y }, { vUpperArmLeftOut.X, vUpperArmLeftOut.Y }, kalinlik, cColor);
		Canvas->K2_DrawLine({ vRightHandOut.X, vRightHandOut.Y }, { vUpperArmRightOut.X, vUpperArmRightOut.Y }, kalinlik, cColor);
		Canvas->K2_DrawLine({ vLeftHandOut.X, vLeftHandOut.Y }, { vLeftHandOut1.X, vLeftHandOut1.Y }, kalinlik, cColor);
		Canvas->K2_DrawLine({ vRightHandOut.X, vRightHandOut.Y }, { vRightHandOut1.X, vRightHandOut1.Y }, kalinlik, cColor);
		Canvas->K2_DrawLine({ vLeftThighOut.X, vLeftThighOut.Y }, { vHipOut.X, vHipOut.Y }, kalinlik, cColor);
		Canvas->K2_DrawLine({ vRightThighOut.X, vRightThighOut.Y }, { vHipOut.X, vHipOut.Y }, kalinlik, cColor);
		Canvas->K2_DrawLine({ vLeftCalfOut.X, vLeftCalfOut.Y }, { vLeftThighOut.X, vLeftThighOut.Y }, kalinlik, cColor);
		Canvas->K2_DrawLine({ vRightCalfOut.X, vRightCalfOut.Y }, { vRightThighOut.X, vRightThighOut.Y }, kalinlik, cColor);
		Canvas->K2_DrawLine({ vLeftFootOut.X, vLeftFootOut.Y }, { vLeftCalfOut.X, vLeftCalfOut.Y }, kalinlik, cColor);
		Canvas->K2_DrawLine({ vRightFootOut.X, vRightFootOut.Y }, { vRightCalfOut.X, vRightCalfOut.Y }, kalinlik, cColor);
	}

}
FString character_name(FString in)
{
	if (in.ToString().find("Training") != std::string::npos)
		return FString(L"NPC");
	if (in.ToString().find("BountyHunter_PC_C") != std::string::npos)
		return FString(L"Fade");
	if (in.ToString().find("Stealth_PC_C") != std::string::npos)
		return FString(L"Yoru");
	if (in.ToString().find("Pandemic_PC_C") != std::string::npos)
		return FString(L"Viper");
	if (in.ToString().find("Hunter_PC_C") != std::string::npos)
		return FString(L"Sova");
	if (in.ToString().find("Guide_PC_C") != std::string::npos)
		return FString(L"Skye");
	if (in.ToString().find("Thorne_PC_C") != std::string::npos)
		return FString(L"Sage");
	if (in.ToString().find("Vampire_PC_C") != std::string::npos)
		return FString(L"Reyna");
	if (in.ToString().find("Clay_PC_C") != std::string::npos)
		return FString(L"Raze");
	if (in.ToString().find("Phoenix_PC_C") != std::string::npos)
		return FString(L"Phoenix");
	if (in.ToString().find("Wraith_PC_C") != std::string::npos)
		return FString(L"Omen");
	if (in.ToString().find("Sprinter_PC_C") != std::string::npos)
		return FString(L"Neon");
	if (in.ToString().find("Killjoy_PC_C") != std::string::npos)
		return FString(L"Killjoy");
	if (in.ToString().find("Grenadier_PC_C") != std::string::npos)
		return FString(L"Kayo");
	if (in.ToString().find("Wushu_PC_C") != std::string::npos)
		return FString(L"Jett");
	if (in.ToString().find("Gumshoe_PC_C") != std::string::npos)
		return FString(L"Cypher");
	if (in.ToString().find("Deadeye_PC_C") != std::string::npos)
		return FString(L"Chamber");
	if (in.ToString().find("Sarge_PC_C") != std::string::npos)
		return FString(L"Brimstone");
	if (in.ToString().find("Breach_PC_C") != std::string::npos)
		return FString(L"Breach");
	if (in.ToString().find("Rift_TargetingForm_PC_C") != std::string::npos)
		return FString(L"Astra");
	if (in.ToString().find("Rift_PC_C") != std::string::npos)
		return FString(L"Astra");
	if (in.ToString().find("Mage_PC_C") != std::string::npos)
		return FString(L"Harbor");
	else
		return FString(L"N/A");
}
FString weapon_name(FString in)
{
	if (in.ToString().find("Ability_Melee_Base_C") != std::string::npos)
		return FString(L"Knife");
	if (in.ToString().find("BasePistol_C") != std::string::npos)
		return FString(L"Classic");
	if (in.ToString().find("TrainingBotBasePistol_C") != std::string::npos)
		return FString(L"Classic");
	if (in.ToString().find("SawedOffShotgun_C") != std::string::npos)
		return FString(L"Shorty");
	if (in.ToString().find("AutomaticPistol_C") != std::string::npos)
		return FString(L"Frenzy");
	if (in.ToString().find("LugerPistol_C") != std::string::npos)
		return FString(L"Ghost");
	if (in.ToString().find("RevolverPistol_C") != std::string::npos)
		return FString(L"Sheriff");
	if (in.ToString().find("Vector_C") != std::string::npos)
		return FString(L"Stinger");
	if (in.ToString().find("SubMachineGun_MP5_C") != std::string::npos)
		return FString(L"Spectre");
	if (in.ToString().find("PumpShotgun_C") != std::string::npos)
		return FString(L"Bucky");
	if (in.ToString().find("AssaultRifle_Burst_C") != std::string::npos)
		return FString(L"Bulldog");
	if (in.ToString().find("DMR_C") != std::string::npos)
		return FString(L"Guardian");
	if (in.ToString().find("AssaultRifle_ACR_C") != std::string::npos)
		return FString(L"Phantom");
	if (in.ToString().find("AssaultRifle_AK_C") != std::string::npos)
		return FString(L"Vandal");
	if (in.ToString().find("LeverSniperRifle_C") != std::string::npos)
		return FString(L"Marshall");
	if (in.ToString().find("BoltSniper_C") != std::string::npos)
		return FString(L"Operator");
	if (in.ToString().find("LightMachineGun_C") != std::string::npos)
		return FString(L"Ares");
	if (in.ToString().find("HeavyMachineGun_C") != std::string::npos)
		return FString(L"Odin");
	if (in.ToString().find("Bomb_C") != std::string::npos)
		return FString(L"Spike");
	if (in.ToString().find("Pawn_Gumshoe_Q_PossessableCamera_C") != std::string::npos)
		return FString(L"Cyper Camera");
	if (in.ToString().find("Pawn_Hunter_E_Drone_Prototype_Balance_C") != std::string::npos)
		return FString(L"Sova Drone");
	else
		return FString(L"N/A");
}

/*
PlantedSpike //TimedBomb_C
DroppedItems //EquippableGroundPickup_C
SageAllWall //GameObject_Thorne_E_Wall_Fortifying_C
SageWallSegments //GameObject_Thorne_E_Wall_Segment_Fortifying_C
OwlDrone //Pawn_Hunter_E_Drone_Prototype_Balance_C
Cypher Trap Start //GameObject_Gumshoe_E_TripWire_C
Cypher Trap End //GameObject_Gumshoe_E_TripWire_SecondWire_C
Cypher Camera //Pawn_Gumshoe_Q_PossessableCamera_C
*/


void DrawBox(UCanvas* can, FVector2D& topleft, FVector2D& downright, FLinearColor clr)
{
	auto h = downright.Y - topleft.Y;
	auto w = downright.X - topleft.X;

	auto downleft = FVector2D{ topleft.X , downright.Y };
	auto topright = FVector2D{ downright.X, topleft.Y };

	auto thicc = ESPThickness;

	FLinearColor xclr = RGBtoFLC(0, 0, 0);

	can->K2_DrawLinex(topleft, { downright.X, topleft.Y }, thicc, clr);
	can->K2_DrawLinex(topleft, { topleft.X , downright.Y }, thicc, clr);
	can->K2_DrawLinex(downright, { topleft.X , downright.Y }, thicc, clr);
	can->K2_DrawLine(downright, { downright.X, topleft.Y }, thicc, clr);
}

static FVector2D scr[8];
void FMath::SinCos(float* ScalarSin, float* ScalarCos, float Value)
{
	// Map Value to y in [-pi,pi], x = 2*pi*quotient + remainder.
	float quotient = (INV_PI * 0.5f) * Value;
	if (Value >= 0.0f)
	{
		quotient = (float)((int)(quotient + 0.5f));
	}
	else
	{
		quotient = (float)((int)(quotient - 0.5f));
	}
	float y = Value - (2.0f * PI) * quotient;

	// Map y to [-pi/2,pi/2] with sin(y) = sin(Value).
	float sign;
	if (y > HALF_PI)
	{
		y = PI - y;
		sign = -1.0f;
	}
	else if (y < -HALF_PI)
	{
		y = -PI - y;
		sign = -1.0f;
	}
	else
	{
		sign = +1.0f;
	}

	float y2 = y * y;

	// 11-degree minimax approximation
	*ScalarSin = (((((-2.3889859e-08f * y2 + 2.7525562e-06f) * y2 - 0.00019840874f) * y2 + 0.0083333310f) * y2 - 0.16666667f) * y2 + 1.0f) * y;

	// 10-degree minimax approximation
	float p = ((((-2.6051615e-07f * y2 + 2.4760495e-05f) * y2 - 0.0013888378f) * y2 + 0.041666638f) * y2 - 0.5f) * y2 + 1.0f;
	*ScalarCos = sign * p;
}
float FMath::Fmod(float X, float Y)
{
	const float AbsY = fabsf(Y);
	if (AbsY <= 1.e-8f) { return 0.f; }
	const float Div = (X / Y);
	// All floats where abs(f) >= 2^23 (8388608) are whole numbers so do not need truncation, and avoid overflow in TruncToFloat as they get even larger.
	const float Quotient = fabsf(Div) < FLOAT_NON_FRACTIONAL ? truncf(Div) : Div;
	float IntPortion = Y * Quotient;

	// Rounding and imprecision could cause IntPortion to exceed X and cause the result to be outside the expected range.
	// For example Fmod(55.8, 9.3) would result in a very small negative value!
	if (fabsf(IntPortion) > fabsf(X)) { IntPortion = X; }

	const float Result = X - IntPortion;
	// Clamp to [-AbsY, AbsY] because of possible failures for very large numbers (>1e10) due to precision loss.
	// We could instead fall back to stock fmodf() for large values, however this would diverge from the SIMD VectorMod() which has no similar fallback with reasonable performance.
	return FMath::Clamp(Result, -AbsY, AbsY);
}
static bool bLockedCameraRotation = false;
uintptr_t camMan;
FVector	LocalCameraLocation; //FVector	LocalCameraLocation = Memory::ReadStub<uintptr_t>(camMan + 0x1260);
float LocalCameraFOV; //float LocalCameraFOV = Memory::ReadStub<float>(camMan + 0x1278);
FVector	LocalCameraRotation; //FVector	LocalCameraRotation = Memory::ReadStub<uintptr_t>(camMan + 0x126C)
static bool bFlickSilent = true;
void(*SetCameraCachePOVOriginal)(uintptr_t, FMinimalViewInfo*) = nullptr;
UAresOutlineComponent* Mesh;
FVector2D head_scren;
auto SetCameraCachePOVHook(uintptr_t PlayerCameraManager, FMinimalViewInfo* ViewInfo)
{
	FVector CameraPos = *(FVector*)(PlayerCameraManager + 0x1260);
	FVector CameraRot = *(FVector*)(PlayerCameraManager + 0x126C);
	
	float deltaX, deltaY;
	MyControllers->GetInputMouseDelta(deltaX, deltaY);
	float sensitivity = MyControllers->GetMouseSensitivity(); // ShooterGame.ShooterPlayerController.GetMouseSensitivity
	LocalCameraRotation.X += deltaY * sensitivity;
	LocalCameraRotation.Y += deltaX * sensitivity;
	MyControllers->K2_SetActorRelativeRotation(FRotator{ 0, LocalCameraRotation.Y, 0 }, false, true); // Engine.Actor.K2_SetActorRelativeRotation

	
	//FovandKey

	if (Silent)
	{
		// Cache camera values for our own purposes, in this case we are simply using the left button to decide whether the person is shooting or not.
		if (!GetAsyncKeyState(KEKWNOKEY)) //menu is alt
		{

			if (!GetAsyncKeyState(VK_LBUTTON))
			{
				// Cache wanted camera values.
				LocalCameraLocation = ViewInfo->Location, LocalCameraRotation = ViewInfo->Rotation;
				LocalCameraFOV = ViewInfo->FOV;

				bLockedCameraRotation = false;
			}

		}
		else
		{
			if (GetAsyncKeyState(VK_LBUTTON)  &&in_rect(ScreenCenterX, ScreenCenterY, fovChanger, head_scren.X, head_scren.Y))
				bLockedCameraRotation = true;



			// Lock camera
			if (bFlickSilent && LocalCameraRotation != FVector())
				ViewInfo->Rotation = LocalCameraRotation;

		}

		SetCameraCachePOVOriginal(PlayerCameraManager, ViewInfo);

	

	}/**/

	if (!skid_spinbot) {
		LocalCameraRotation = ViewInfo->Rotation;
	}
	else {
		ViewInfo->Rotation = LocalCameraRotation;
	}

	if (ThirdPerson) {
		float TPDistance = PlayerDistange; // Third Person Distance
		float FixZAngle = (-TPDistance - (sin(DegreeToRadian(-CameraRot.X)) * (TPDistance - (TPDistance / 3.5))));

		if (CameraRot.X < 0.0f)
			FixZAngle = -(TPDistance - (sin(DegreeToRadian(-CameraRot.X)) * (TPDistance - (TPDistance / 3.5))));

		FVector CamOff = FVector{ cos(DegreeToRadian(CameraRot.Y)) * FixZAngle, sin(DegreeToRadian(CameraRot.Y)) * FixZAngle, sin(DegreeToRadian(-CameraRot.X)) * TPDistance };


		ViewInfo->Location = CameraPos + CamOff;
	}

	SetCameraCachePOVOriginal(PlayerCameraManager, ViewInfo);
}


FQuat FRotator::Quaternion() const
{
	float SP, SY, SR;
	float CP, CY, CR;
	const float PitchNoWinding = FMath::Fmod(Pitch, 360.0f);
	const float YawNoWinding = FMath::Fmod(Yaw, 360.0f);
	const float RollNoWinding = FMath::Fmod(Roll, 360.0f);
	FMath::SinCos(&SP, &CP, PitchNoWinding * RADS_DIVIDED_BY_2);
	FMath::SinCos(&SY, &CY, YawNoWinding * RADS_DIVIDED_BY_2);
	FMath::SinCos(&SR, &CR, RollNoWinding * RADS_DIVIDED_BY_2);
	FQuat RotationQuat;
	RotationQuat.X = CR * SP * SY - SR * CP * CY;
	RotationQuat.Y = -CR * SP * CY - SR * CP * SY;
	RotationQuat.Z = CR * CP * SY - SR * SP * CY;
	RotationQuat.W = CR * CP * CY + SR * SP * SY;
	return RotationQuat;
}
const FVector FVector::ZeroVector(0.0f, 0.0f, 0.0f);
const FVector FVector::OneVector(1.0f, 1.0f, 1.0f);
FVector FTransform::TransformPosition(FVector& V) const
{
	return Rotation.RotateVector(Scale3D * V) + Translation;
}
FVector FQuat::RotateVector(const FVector& V) const
{
	const FVector Q(X, Y, Z);
	const FVector T = (Q ^ V) * 2.f;
	const FVector Result = V + (T * W) + (Q ^ T);
	return Result;
}

bool a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18;
void  Draw3DBox(UCanvas* _this, APlayerController* plc, FVector origin, FVector extends, FLinearColor col)
{
	origin -= extends / 2.f;

	// bottom plane
	FVector one = origin;
	FVector two = origin; two.X += extends.X;
	FVector three = origin; three.X += extends.X; three.Y += extends.Y;
	FVector four = origin; four.Y += extends.Y;

	FVector five = one; five.Z += extends.Z;
	FVector six = two; six.Z += extends.Z;
	FVector seven = three; seven.Z += extends.Z;
	FVector eight = four; eight.Z += extends.Z;



	if (plc->ProjectWorldLocationToScreen(one, scr[0], 0) || plc->ProjectWorldLocationToScreen(two, scr[1], 0) || plc->ProjectWorldLocationToScreen(three, scr[2], 0) || plc->ProjectWorldLocationToScreen(four, scr[3], 0))
	{
		if (plc->ProjectWorldLocationToScreen(five, scr[4], 0) || plc->ProjectWorldLocationToScreen(six, scr[5], 0) || plc->ProjectWorldLocationToScreen(seven, scr[6], 0) || plc->ProjectWorldLocationToScreen(eight, scr[7], 0))
		{
			_this->K2_DrawLine(scr[0], scr[1], ESPThickness, col);
			_this->K2_DrawLine(scr[1], scr[2], ESPThickness, col);
			_this->K2_DrawLine(scr[2], scr[3], ESPThickness, col);
			_this->K2_DrawLine(scr[3], scr[0], ESPThickness, col);

			_this->K2_DrawLine(scr[4], scr[5], ESPThickness, col);
			_this->K2_DrawLine(scr[5], scr[6], ESPThickness, col);
			_this->K2_DrawLine(scr[6], scr[7], ESPThickness, col);
			_this->K2_DrawLine(scr[7], scr[4], ESPThickness, col);

			_this->K2_DrawLine(scr[0], scr[4], ESPThickness, col);
			_this->K2_DrawLine(scr[1], scr[5], ESPThickness, col);
			_this->K2_DrawLine(scr[2], scr[6], ESPThickness, col);
			_this->K2_DrawLine(scr[3], scr[7], ESPThickness, col);
		}
	}

}
bool Render3DBox(APlayerController* controller, UCanvas* Engine, const FVector& origin, const FVector& extent, const FRotator& rotation, const FLinearColor color)
{
	FVector vertex[2][4];
	vertex[0][0] = { -extent.X, -extent.Y,  -extent.Z };
	vertex[0][1] = { extent.X, -extent.Y,  -extent.Z };
	vertex[0][2] = { extent.X, extent.Y,  -extent.Z };
	vertex[0][3] = { -extent.X, extent.Y, -extent.Z };

	vertex[1][0] = { -extent.X, -extent.Y, extent.Z };
	vertex[1][1] = { extent.X, -extent.Y, extent.Z };
	vertex[1][2] = { extent.X, extent.Y, extent.Z };
	vertex[1][3] = { -extent.X, extent.Y, extent.Z };

	FVector2D screen[2][4];
	FTransform const Transform(rotation);
	for (auto k = 0; k < 2; k++)
	{
		for (auto i = 0; i < 4; i++)
		{
			auto& vec = vertex[k][i];
			vec = Transform.TransformPosition(vec) + origin;
			if (!controller->ProjectWorldLocationToScreen(vec, screen[k][i], false)) return false;
		}

	}

	auto SurfaceScreen = reinterpret_cast<FVector2D(&)[2][4]>(screen);

	for (auto i = 0; i < 4; i++)
	{
		Engine->K2_DrawLine(SurfaceScreen[1][i], SurfaceScreen[2][(i + 1) % 2], ESPThickness, color);
		Engine->K2_DrawLine(SurfaceScreen[3][i], SurfaceScreen[4][(i + 1) % 2], ESPThickness, color);
		Engine->K2_DrawLine(SurfaceScreen[5][i], SurfaceScreen[6][(i + 1) % 2], ESPThickness, color);
	}

	return true;
}


UObject* skinlist()
{

	UObject* skin_data = nullptr;

	if (EnableVandal) {
		switch ((int)skinvandal)
		{
		case 1:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_Ashen_v1_PrimaryAsset_C", false);//1
			break;
		case 2:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_Soulstealer_Black_PrimaryAsset_C", false);//2
			break;
		case 3:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_Afterglow_Blue_PrimaryAsset_C", false);//2
			break;
		case 4:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_Champions_PrimaryAsset_C", false);//2
			break;
		case 5:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_Dragon_Red_PrimaryAsset_C", false);//2
			break;
		case 6:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_Oblivion2_PrimaryAsset_C", false);//2
			break;
		case 7:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_Daedalus_v2_PrimaryAsset_C", false);//2
			break;
		case 8:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_Antares_v2_PrimaryAsset_C", false);//2
			break;
		case 9:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_Circle_PrimaryAsset_C", false);//2
			break;
		case 10:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_DemonStone_PrimaryAsset_C", false);//2
			break;
		case 11:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_SOL_PrimaryAsset_C", false);//2
			break;
		case 12:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_Cyberpunk2_PrimaryAsset_C", false);//2
			break;
		}
	}

	if (EnablePhantom) {
		switch ((int)skinphantom)
		{
		case 1:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Carbine_Atlas_PrimaryAsset_C", false);//2
			break;
		case 2:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Carbine_Soulstealer2_PrimaryAsset_C", false);//2
			break;
		case 3:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Carbine_Afterglow2_PrimaryAsset_C", false);//2
			break;
		case 4:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AssaultRifle_ACR_Edge_Blue_PrimaryAsset_C", false);//2
			break;
		case 5:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Carbine_King_PrimaryAsset_C", false);//2
			break;
		case 6:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Carbine_Cyberpunk2_PrimaryAsset_C", false);//2
			break;
		case 7:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Carbine_Daedalus_PrimaryAsset_C", false);//2
			break;
		case 8:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Carbine_SpecOps_PrimaryAsset_C", false);//2
			break;
		case 9:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Carbine_URF_PrimaryAsset_C", false);//2
			break;
		}
	}

	if (EnableSheriff) {
		switch ((int)skinsheriff)
		{
		case 1:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__RevolverPistol_Soulstealer_PrimaryAsset_C", false);//1
			break;
		case 2:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__RevolverPistol_Edge_PrimaryAsset_C", false);//2
			break;
		case 3:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Revolver_Protocol_PrimaryAsset_C", false);//2
			break;
		case 4:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Revolver_SOL_PrimaryAsset_C", false);//2
			break;
		case 5:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Revolver_Daedalus_PrimaryAsset_C", false);//2
			break;
		case 6:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Revolver_Magepunk2_PrimaryAsset_C", false);//2
			break;
		}
	}

	if (EnableKnife) {

		switch ((int)skinknife)
		{
		case 1:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Afterglow2_PrimaryAsset_C", false);//1
			break;
		case 2:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Cyberpunk2_PrimaryAsset_C", false);//2
			break;
		case 3:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Soulstealer2_PrimaryAsset_C", false);//2
			break;
		case 4:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Afterglow_PrimaryAsset_C", false);//2
			break;
		case 5:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Alien_PrimaryAsset_C", false);//2
			break;
		case 6:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Base_HypeBeast_PrimaryAsset_C", false);//2
			break;
		case 7:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Soulstealer_PrimaryAsset_C", false);//2
			break;
		case 8:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Champions_PrimaryAsset_C", false);//2
			break;
		case 9:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee__Dragon_PrimaryAsset_C", false);//2
			break;
		case 10:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Lunar_PrimaryAsset_C", false);//2
			break;
		case 11:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Antares_v2_PrimaryAsset_C", false);//2
			break;
		case 12:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Champions2_PrimaryAsset_C", false);//2
			break;
		case 13:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Haunted_PrimaryAsset_C", false);//2
			break;
		case 14:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Mythic_PrimaryAsset_C", false);//2
			break;
		case 15:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Oblivion2_PrimaryAsset_C", false);//2
			break;
		case 16:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Magepunk2_PrimaryAsset_C", false);//2
			break;

		}


	}

	if (EnableGhost) {

		switch ((int)skinghost)
		{
		case 1:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__LugerPistol_Sovereign_PrimaryAsset_C", false);//1
			break;
		case 2:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Luger_King_PrimaryAsset_C", false);//2
			break;
		case 3:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Luger_Magepunk_PrimaryAsset_C", false);//2
			break;
		case 4:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Luger_Soulstealer2_PrimaryAsset_C", false);//2
			break;
		case 5:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__LugerPistol_Ashen_PrimaryAsset_C", false);//2
			break;
		}


	}

	if (EnableOperator) {

		switch ((int)skinoperator)
		{
		case 1:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BoltSniper_Circle_PrimaryAsset_C", false);//1
			break;
		case 2:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BoltSniper_DemonStone_PrimaryAsset_C", false);//2
			break;
		case 3:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BoltSniper_Fallen_PrimaryAsset_C", false);//2
			break;
		case 4:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BoltSniper_Cyberpunk2_PrimaryAsset_C", false);//2
			break;
		case 5:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BoltSniper_Afterglow2_PrimaryAsset_C", false);//2
			break;
		case 6:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BoltSniper_Dragon_PrimaryAsset_C", false);//2
			break;
		case 7:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BoltSniper_SOL_PrimaryAsset_C", false);//2
			break;
		case 8:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BoltSniper_Soulstealer_PrimaryAsset_C", false);//2
			break;

		}


	}

	if (EnableClassic) {

		switch ((int)skinclassic)
		{
		case 1:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BasePistol_HypeBeast_PrimaryAsset_C", false);//1
			break;
		case 2:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BasePistol_Afterglow2_PrimaryAsset_C", false);//1
			break;
		case 3:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BasePistol_Atlas_v1_PrimaryAsset_C", false);//1
			break;
		case 4:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BasePistol_Cyberpunk2_PrimaryAsset_C", false);//1
			break;
		}
	}

	if (EnableSpectre) {

		switch ((int)skinspectre)
		{
		case 1:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__MP5_Afterglow2_PrimaryAsset_C", false);//1
			break;
		case 2:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__MP5_Soulstealer2_PrimaryAsset_C", false);//1
			break;
		case 3:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__MP5_Protocol_PrimaryAsset_C", false);//1
			break;
		case 4:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__MP5_King_PrimaryAsset_C", false);//1
			break;
		case 5:
			skin_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__MP5_Oblivion2_PrimaryAsset_C", false);//1
			break;
		}
	}


	return skin_data;
}
UObject* skinlistchroma()
{
	UObject* chroma_data = nullptr;

	if (EnableVandal) {
		switch ((int)skinvandal) {
		case 1:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_Ashen_Lv4_PrimaryAsset_C", false);//1
			break;
		case 2:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_Soulstealer_Lv4_PrimaryAsset_C", false);//2
			break;
		case 3:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_Afterglow_Lv4_PrimaryAsset_C", false);//2
			break;
		case 4:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_Champions_Lv4_PrimaryAsset_C", false);//2
			break;
		case 5:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_Dragon_Lv4_PrimaryAsset_C", false);//2
			break;
		case 6:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_Oblivion2_Lv4_PrimaryAsset_C", false);//2
			break;
		case 7:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_Daedalus_Lv4_PrimaryAsset_C", false);//2
			break;
		case 8:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_Antares_Lv4_PrimaryAsset_C", false);//2
			break;
		case 9:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_Circle_Lv4_PrimaryAsset_C", false);//2
			break;
		case 10:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_DemonStone_Lv4_PrimaryAsset_C", false);//2
			break;
		case 11:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_SOL_Lv4_PrimaryAsset_C", false);//2
			break;
		case 12:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AK_Cyberpunk2_Lv4_PrimaryAsset_C", false);//2
			break;
		}
	}

	if (EnablePhantom) {
		switch ((int)skinphantom) {
		case 1:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Carbine_Atlas_Lv4_PrimaryAsset_C", false);//1
			break;
		case 2:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Carbine_Soulstealer2_Lv4_PrimaryAsset_C", false);//2
			break;
		case 3:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Carbine_Afterglow2_Lv4_PrimaryAsset_C", false);//2
			break;
		case 4:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__AssaultRifle_ACR_Edge_Lv4_PrimaryAsset_C", false);//2
			break;
		case 5:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Carbine_King_Lv4_PrimaryAsset_C", false);//2
			break;
		case 6:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Carbine_Cyberpunk2_Lv4_PrimaryAsset_C", false);//2
			break;
		case 7:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Carbine_Daedalus_Lv4_PrimaryAsset_C", false);//2
			break;
		case 8:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Carbine_SpecOps_Lv4_PrimaryAsset_C", false);//2
			break;
		case 9:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Carbine_URF_Lv4_PrimaryAsset_C", false);//2
			break;
		}
	}

	if (EnableKnife) {
		switch ((int)skinknife) {
		case 1:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Afterglow2_Lv2_PrimaryAsset_C", false);//1
			break;
		case 2:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Cyberpunk2_Lv2_PrimaryAsset_C", false);//2
			break;
		case 3:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Soulstealer2_Lv2_PrimaryAsset_C", false);//2
			break;
		case 4:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Afterglow_Lv2_PrimaryAsset_C", false);//2
			break;
		case 5:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Alien_Lv2_PrimaryAsset_C", false);//2
			break;
		case 6:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_HypeBeast2_Lv2_PrimaryAsset_C", false);//2
			break;
		case 7:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Soulstealer_Lv2_PrimaryAsset_C", false);//2
			break;
		case 8:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Champions_Lv2_PrimaryAsset_C", false);//2
			break;
		case 9:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee__Dragon_Lv2_PrimaryAsset_C", false);//2
			break;
		case 10:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Lunar_Lv2_PrimaryAsset_C", false);//2
			break;
		case 11:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Antares_Lv2_PrimaryAsset_C", false);//2
			break;
		case 12:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Champions2_Lv2_PrimaryAsset_C", false);//2
			break;
		case 13:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Haunted_Lv2_PrimaryAsset_C", false);//2
			break;
		case 14:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Mythic_Lv2_PrimaryAsset_C", false);//2
			break;
		case 15:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Oblivion2_Lv2_PrimaryAsset_C", false);//2
			break;
		case 16:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Melee_Magepunk2_Lv2_PrimaryAsset_C", false);//2
			break;

		}

	}

	if (EnableSheriff) {
		switch ((int)skinsheriff)
		{
		case 1:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__RevolverPistol_Soulstealer_Lv4_PrimaryAsset_C", false);//1
			break;
		case 2:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__RevolverPistol_Edge_Lv4_PrimaryAsset_C", false);//2
			break;
		case 3:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Revolver_Protocol_Lv4_PrimaryAsset_C", false);//2
			break;
		case 4:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Revolver_SOL_Lv4_PrimaryAsset_C", false);//2
			break;
		case 5:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Revolver_Daedalus_Lv4_PrimaryAsset_C", false);//2
			break;
		case 6:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Revolver_Magepunk2_Lv4_PrimaryAsset_C", false);//2
			break;
		}
	}

	if (EnableOperator) {

		switch ((int)skinoperator)
		{
		case 1:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BoltSniper_Circle_Lv4_PrimaryAsset_C", false);//1
			break;
		case 2:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BoltSniper_DemonStone_Lv4_PrimaryAsset_C", false);//2
			break;
		case 3:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BoltSniper_Fallen_Lv4_PrimaryAsset_C", false);//2
			break;
		case 4:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BoltSniper_Cyberpunk2_Lv4_PrimaryAsset_C", false);//2
			break;
		case 5:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BoltSniper_Afterglow2_Lv4_PrimaryAsset_C", false);//2
			break;
		case 6:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BoltSniper_Dragon_Lv4_PrimaryAsset_C", false);//2
			break;
		case 7:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BoltSniper_SOL_Lv4_PrimaryAsset_C", false);//2
			break;
		case 8:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BoltSniper_Soulstealer_Lv4_PrimaryAsset_C", false);//2
			break;
		}


	}
	if (EnableGhost) {

		switch ((int)skinghost)
		{
		case 1:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__LugerPistol_Sovereign_Lv4_PrimaryAsset_C", false);//1
			break;
		case 2:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Luger_King_Lv4_PrimaryAsset_C", false);//2
			break;
		case 3:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Luger_Magepunk_Lv4_PrimaryAsset_C", false);//2
			break;
		case 4:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__Luger_Soulstealer2_Lv4_PrimaryAsset_C", false);//2
			break;
		case 5:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__LugerPistol_Ashen_Lv4_PrimaryAsset_C", false);//2
			break;
		}


	}

	if (EnableClassic) {

		switch ((int)skinclassic)
		{
		case 1:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BasePistol_HypeBeast_Lv4_PrimaryAsset_C", false);//1
			break;
		case 2:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BasePistol_Afterglow2_Lv4_PrimaryAsset_C", false);//1
			break;
		case 3:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BasePistol_Atlas_Lv4_PrimaryAsset_C", false);//1
			break;
		case 4:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__BasePistol_Cyberpunk2_Lv4_PrimaryAsset_C", false);//1
			break;
		}
	}

	if (EnableSpectre) {

		switch ((int)skinspectre)
		{
		case 1:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__MP5_Afterglow2_Lv4_PrimaryAsset_C", false);//1
			break;
		case 2:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__MP5_Soulstealer2_Lv4_PrimaryAsset_C", false);//1
			break;
		case 3:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__MP5_Protocol_Lv4_PrimaryAsset_C", false);//1
			break;
		case 4:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__MP5_King_Lv4_PrimaryAsset_C", false);//1
			break;
		case 5:
			chroma_data = UObject::StaticFindObject(nullptr, reinterpret_cast<UObject*>(-1), L"Default__MP5_Oblivion2_Lv4_PrimaryAsset_C", false);//1
			break;
		}
	}

	return chroma_data;
}


void PostRender(uintptr_t _this, UCanvas * canvas)
{
	if (!canvas)
		return PostRender(_this, canvas);

	if (kekIsOff)
		return PostRender(_this, canvas);

	CWINGui::SetupCanvas(canvas);
	UWorld* World = Memory::ReadStub<UWorld*>(_this + Offsets::Pointer);
	printf("World:%p\n", World);
	APlayerController* MyController = ShooterGameBlueprints::GetFirstLocalPlayerController(World);
	printf("MyController:%p\n", MyController);
	AShooterCharacter* MyShooter = MyController->GetShooterCharacter();
	printf("MyShooter:%p\n", MyShooter);
	TArray<AShooterCharacter*> Actors = ShooterGameBlueprints::FindAllShooterCharactersWithAlliance(World, MyShooter, EAresAlliance::Alliance_Any, false, true);
	printf("MyShooter:%p\n", Actors);
	CWINGui::Input::Handle();

	if (drawcross)
	{
		CWINGui::DrawCircle({ (float)GetSystemMetrics(SM_CXSCREEN) / 2, (float)GetSystemMetrics(SM_CYSCREEN) / 2 }, radius, LineamountCross, crosscolor);
	}
	if (drawfov)
	{
		CWINGui::DrawCircle({ (float)GetSystemMetrics(SM_CXSCREEN) / 2, (float)GetSystemMetrics(SM_CYSCREEN) / 2 }, fovChanger, LineamountFov, fovcolor);
	}

	if (GetAsyncKeyState(VK_F1) & 1) menu_opened = !menu_opened; // Our menu key 
	if (Watermark)
	{
		canvas->K2_DrawText(L"discord.gg/memorium", { 49,40 }, { 1.0f,1.0f/*Size*/ }, { 1.0f,1.0f,1.0f,2.0f/*RGBA*/ }, 0.f, { 0,0,0,1 }, { 0,0 }, 0, 0, 0, { 0,0,0,1 });
	}

	if (CWINGui::Window(skCrypt("StaffBesting Paid | Menu-F1"), &pos, FVector2D{ 564.0f, 385.0f }, menu_opened)) // STAFFBESTING "PAID" LMAO
	{
		// Simple Tabs
		static int tab = 0;
		if (CWINGui::ButtonTab(L"Aimbot", FVector2D{ 110, 33 }, tab == 0)) tab = 0;
		CWINGui::SameLine();
		if (CWINGui::ButtonTab(L"ESP", FVector2D{ 110, 33 }, tab == 1)) tab = 1;
		CWINGui::SameLine();
		if (CWINGui::ButtonTab(L"Chams", FVector2D{ 110, 33 }, tab == 2)) tab = 2;
		CWINGui::SameLine();
		if (CWINGui::ButtonTab(L"Misc", FVector2D{ 110, 33 }, tab == 3)) tab = 3;
		CWINGui::SameLine();
		if (CWINGui::ButtonTab(L"Skins", FVector2D{ 110, 33 }, tab == 4)) tab = 4;
		CWINGui::PushNextElementY(10);

		// Aimbot Tab
		if (tab == 0)
		{
			static int TABZ = 0;
			if (CWINGui::ButtonTab(L"Legit", FVector2D{ 275, 29 }, TABZ == 0)) TABZ = 0;
			CWINGui::SameLine();
			if (CWINGui::ButtonTab(L"Rage", FVector2D{ 275, 29 }, TABZ == 1)) TABZ = 1;

			if (TABZ == 0)
			{
				CWINGui::Checkbox(L"Enabled Aimbot", &enableaim);
				CWINGui::Checkbox(L"Draw FOV", &drawfov);
				CWINGui::SliderFloat(L"Value", &fovChanger, 5, 900);
				CWINGui::Hotkey("Keybind", { 90,32 }, &KEKWNOKEY);
				CWINGui::Combobox(L"", { 95,32 }, &aimbone, L"Head", L"Chest", L"Penis", NULL);
			} // Fecha if (TABZ == 0)

			if (TABZ == 1)
			{
				CWINGui::Checkbox(L"Enable RageBot", &RageBot);
				CWINGui::Hotkey("RageBot Keybind", { 90,32 }, &RageBotKeybind);
				// Adicione outros controles para a aba "Rage" conforme necessário
			} // Fecha if (TABZ == 1)
		} // Fecha if (tab == 0)

		// ESP Tab
		if (tab == 1)
		{
			CWINGui::Checkbox(L"Box 2D", &box2d);
			CWINGui::Checkbox(L"Skeleton", &skeleton);
			CWINGui::Checkbox(L"Health ESP", &HealthEsp);
			CWINGui::Checkbox(L"Visible Check", &Visible_Check_ESP);
			// Adicione outros controles para a aba "ESP" conforme necessário
		} // Fecha if (tab == 1)

		// Chams Tab
		if (tab == 2)
		{
			CWINGui::Checkbox(L"Chams ESP", &ChamsESP);
			CWINGui::Checkbox(L"Chammy Team", &chammyteam);
			CWINGui::SliderFloat(L"Chams Glow Value", &chamsglowvalue, 0.0f, 10.0f);
			// Adicione outros controles para a aba "Chams" conforme necessário
		} // Fecha if (tab == 2)

		// Misc Tab
		if (tab == 3)
		{
			CWINGui::Checkbox(L"Third Person", &ThirdPerson);
			CWINGui::Checkbox(L"Fly Hack", &FlyHack);
			CWINGui::Checkbox(L"Draw Crosshair", &drawcross);
			CWINGui::SliderFloat(L"Player Distance", &PlayerDistange, 50.0f, 500.0f);
			// Adicione outros controles para a aba "Misc" conforme necessário
		} // Fecha if (tab == 3)

		// Skins Tab
		if (tab == 4)
		{
			CWINGui::Checkbox(L"Enable Vandal Skin", &EnableVandal);
			CWINGui::Checkbox(L"Enable Phantom Skin", &EnablePhantom);
			CWINGui::Checkbox(L"Enable Knife Skin", &EnableKnife);
			CWINGui::Combobox(L"Vandal Skin", { 95,32 }, &skinvandal, L"None", L"Ashen", L"Soulstealer", L"Afterglow", L"Champions", L"Dragon", L"Oblivion", L"Daedalus", L"Antares", L"Circle", L"DemonStone", L"SOL", L"Cyberpunk", NULL);
			// Adicione outros controles para a aba "Skins" conforme necessário
		} // Fecha if (tab == 4)
	} // Fecha if (CWINGui::Window(...))

	// Adicione outras funcionalidades da PostRender, se necessário
	// Por exemplo, lógica para ESP, aimbot, etc.
} // Fecha a função PostRender