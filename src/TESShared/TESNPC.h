// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESNPC.h).
#ifndef TESSHARED_TESNPC_H
#define TESSHARED_TESNPC_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "SDK/FaceGen/FanControls.hpp"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESRaceForm.h"

class Actor;
class Character;
class TESClass;
class TESHair;
class TESEyes;
struct FaceGenUndo;
struct FaceGenNpcData;
class NiTexture;
class BSFaceGenNiNode;
template <class T> class NiPointer;

// DATA subrecord of an NPC: skill levels.
// Type location src: FNV PDB.
// CLASS NPC_DATA. Name src: OR PDB
struct NPC_DATA
{
    UInt8 cSkill[21];               // 00. Name src: OR PDB
};

// Non-player character base form (NPC_). Field names follow xOBSE.
// Type location src: OR PDB.
// CLASS TESNPC. Name src: EXE
class TESNPC : public TESActorBase, public TESRaceForm
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class Actor;
    friend class ClassMenu;
    friend class PlayerCharacter;
    friend class RaceSexMenu;
    friend class Script;
public:

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEyeColor(TESEyes* a);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetHairColor(UInt32 a);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetHairLength(float a);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESRace* GetRace() { return GetFormRace(); }
    // Start of the DATA record (the skill levels).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NPC_DATA* GetData() { return &data; }
protected:
    // GLOBAL PC1.2.1 0x00B362DC XB1.2.1 ? PC1.2 0x00B362DC PC1.1 0x00AF4714 PC1.0 0x00ADBCBC XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> iVampirismAgeOffset;
    // GLOBAL PC1.2.1 0x00B362D4 XB1.2.1 ? PC1.2 0x00B362D4 PC1.1 0x00AF472C PC1.0 0x00ADBCD4 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fNPCGeneticVariation;
public:
    // List of the model paths of the NPC (head parts and body), allocated for the caller.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005234F0 XB1.2.1 0x8227A648 PC1.2 0x00523720 PC1.1 0x005195C0 PC1.0 0x00519D00 XB1.0 ?.
    BSSimpleList<const char*>* BuildDefaultModelList(bool abArmor, bool abWeapon);
    // Builds the head and face nodes of the NPC.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00523220 XB1.2.1 ? PC1.2 0x00523450 PC1.1 0x00518720 PC1.0 0x00518E60 XB1.0 ?.
    void InitHead(BSFaceGenNiNode*& arHead, BSFaceGenNiNode*& arFace);
    // Hides or shows the hair, ears and body nodes depending on the worn equipment.
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00524280 XB1.2.1 0x82275B60 PC1.2 0x00524260 PC1.1 0x00518340 PC1.0 0x00518A80 XB1.0 ?.
    void InitWorn(TESObjectREFR* apRef, class BipedAnim* apBipedAnim);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00524510 XB1.2.1 0x82275E78 PC1.2 0x005244F0 PC1.1 0x005185C0 PC1.0 0x00518D00 XB1.0 ?.
    void FixDisplayedHeadParts(TESObjectREFR* apRef, NiNode* apNode);
    // Creates the head and face nodes of the NPC and attaches them.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00528A10 XB1.2.1 0x82276B50 PC1.2 0x00528740 PC1.1 0x0051CC00 PC1.0 0x0051D020 XB1.0 ?.
    void AttachHead(TESObjectREFR* apRef, class BipedAnim* apBipedAnim, class BSFaceGenNiNode* apOutNodeBiped, class BSFaceGenNiNode* apOutNodeSkinned);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00523170 XB1.2.1 ? PC1.2 0x005233A0 PC1.1 0x005171A0 PC1.0 0x00517730 XB1.0 ?.
    class BipedAnim* CreateBipedAnim(TESObjectREFR* apRef);
    // Rebuilds the biped and refreshes the 3D of a reference, and of the first person 3D for the player.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00526DB0 XB1.2.1 0x82275A68 PC1.2 0x00526D60 PC1.1 0x0051B5D0 PC1.0 0x0051B9E0 XB1.0 ?.
    void ReplaceRefModel(TESObjectREFR* apRef);
    // Sets up the biped of a reference.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005268D0 XB1.2.1 0x82276010 PC1.2 0x00526880 PC1.1 0x0051AE60 PC1.0 0x0051B270 XB1.0 ?.
    void InitParts(TESObjectREFR* apRef, class BipedAnim* apBipedAnim);
    // Callees of TESNPC::Activate.
    // Message box callback for the yield prompt.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00521B60 XB1.2.1 0x82277088 PC1.2 0x00521D90 PC1.1 0x00517320 PC1.0 0x005178B0 XB1.0 ?.
    static void GetVampireFeedOrTalk();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005221C0 XB1.2.1 0x82273E00 PC1.2 0x005223F0 PC1.1 0x00516B70 PC1.0 0x00517100 XB1.0 ?.
    void GetFaceCoord(FaceGenData& aOutCoord);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00526CA0 XB1.2.1 0x8227B4E8 PC1.2 0x00526C70 PC1.1 0x0051BAE0 PC1.0 0x0051BEB0 XB1.0 ?.
    NiPointer<NiTexture> GetHeadPartModTexture(RACE_HEAD_PART aePart);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00528550 XB1.2.1 0x822754C0 PC1.2 0x00528280 PC1.1 0x0051C780 PC1.0 0x0051CBA0 XB1.0 ?.
    void FixNPCNormals(TESObjectREFR* apRef);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // Whether both facegen head nodes exist (1.0/1.1 only).
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004CF600 PC1.0 0x004CF7E0 XB1.0 ?.
    bool HasHeadModels();
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00522230 XB1.2.1 ? PC1.2 0x00522460 PC1.1 0x00516BE0 PC1.0 0x00517170 XB1.0 ?.
    float GetSexFaceOffset();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005273A0 XB1.2.1 0x82272520 PC1.2 0x005270D0 PC1.1 0x0051C2F0 PC1.0 0x0051C710 XB1.0 ?.
    void RandomizeFaceCoord(bool abLockAge, bool abLockComplexion, bool abLockHairlength);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005263B0 XB1.2.1 0x82279710 PC1.2 0x00526360 PC1.1 0x0051A930 PC1.0 0x0051AD40 XB1.0 ?.
    void SwapEyes(TESEyes* apSwapToEyes);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00527860 XB1.2.1 0x82279C68 PC1.2 0x00527590 PC1.1 0x0051D5F0 PC1.0 0x0051DA10 XB1.0 ?.
    void SetAge(SInt32 aiAge);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00522260 XB1.2.1 ? PC1.2 0x00522490 PC1.1 0x005177A0 PC1.0 0x00517EE0 XB1.0 ?.
    void ClearHeadIfPossible();
    // Drops both face nodes.

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00405CE0 XB1.2.1 0x8211B880 PC1.2 0x00405CB0 PC1.1 0x00405650 PC1.0 0x004055F0 XB1.0 ?.
    void ClearHead();

    // Rebuilds the face nodes for a reference.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00525A70 XB1.2.1 0x82276248 PC1.2 0x00525A20 PC1.1 0x0051A1B0 PC1.0 0x0051A5C0 XB1.0 ?.
    void LinearFaceGenHeadLoad(TESObjectREFR* apRef, class BipedAnim* apBipedAnim);
    // Copies the luck attribute of the race for the NPC's sex.

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00522760 XB1.2.1 ? PC1.2 0x00522990 PC1.1 0x00517090 PC1.0 0x00517620 XB1.0 ?.
    void InitDisposition();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00526F00 XB1.2.1 0x8227A5C0 PC1.2 0x00526EB0 PC1.1 0x0051BC50 PC1.0 0x0051C070 XB1.0 ?.
    void RecallUndo();

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005232D0 XB1.2.1 0x82276F38 PC1.2 0x00523500 PC1.1 0x00517240 PC1.0 0x005177D0 XB1.0 ?.
    virtual SInt32 GetActorValue(ActorValue::Index avCode);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00523310 XB1.2.1 0x82276FD0 PC1.2 0x00523540 PC1.1 0x00517290 PC1.0 0x00517820 XB1.0 ?.
    virtual void SetActorValue(ActorValue::Index avCode, SInt32 value);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00526C10 XB1.2.1 0x8227B500 PC1.2 0x00526BD0 PC1.1 0x0051BA40 PC1.0 0x0051BE60 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 mask);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00526C60 XB1.2.1 0x8227B4F0 PC1.2 0x00526C20 PC1.1 0x0051BA90 PC1.0 0x0051BED0 XB1.0 ?.
    virtual void SaveGame(UInt32 mask);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00525380 XB1.2.1 0x82278738 PC1.2 0x00525360 PC1.1 0x0051A130 PC1.0 0x00517980 XB1.0 ?.
    virtual void LoadGame(UInt32 mask, UInt32 unk);

    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005239C0 XB1.2.1 0x8227ACD0 PC1.2 0x00523BF0 PC1.1 0x00519A90 PC1.0 - XB1.0 ?.
    void PresetVampirismActorValue();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00529530 XB1.2.1 0x8227A278 PC1.2 0x00529260 PC1.1 0x0051D9A0 PC1.0 0x0051DDC0 XB1.0 ?.
    void SetVampirismEffect(float afAmount);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00523440 XB1.2.1 ? PC1.2 0x00523670 PC1.1 0x00519490 PC1.0 0x00519BD0 XB1.0 ?.
    UInt16 GetFaceGenSaveSize(Character* apCharacter);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00526230 XB1.2.1 0x822788A0 PC1.2 0x005261E0 PC1.1 0x0051B740 PC1.0 0x0051BB50 XB1.0 ?.
    void SaveFaceGen(Character* apCharacter);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00528D90 XB1.2.1 0x82278A68 PC1.2 0x00528AC0 PC1.1 0x0051CF50 PC1.0 0x0051D370 XB1.0 ?.
    void LoadFaceGen(Character* apCharacter);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00525400 XB1.2.1 0x82279640 PC1.2 0x005253E0 PC1.1 0x005194D0 PC1.0 0x00519C10 XB1.0 ?.
    void InitLoadFaceGen(Character* apCharacter);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005222D0 XB1.2.1 0x82273E90 PC1.2 0x00522500 PC1.1 0x00516C00 PC1.0 0x00517190 XB1.0 ?.
    void InitValues(bool abPC);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005234A0 XB1.2.1 ? PC1.2 0x005236D0 PC1.1 0x00519570 PC1.0 0x00519CB0 XB1.0 ?.
    float GetFactionCrimeGoldMod();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00523F40 XB1.2.1 0x82273880 PC1.2 0x00523F20 PC1.1 0x00519F80 PC1.0 0x00517D50 XB1.0 ?.
    virtual void InitItem();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005233D0 XB1.2.1 0x822787E8 PC1.2 0x00523600 PC1.1 0x00517400 PC1.0 0x00517A00 XB1.0 ?.
    virtual bool FindInFileFast(TESFile* apFile);
    // FUNCTION PC1.2.1 0x00527220 XB1.2.1 0x82271D38 PC1.2 0x00526F50 PC1.1 0x0051C180 PC1.0 0x0051C5A0 XB1.0 ?.
    TESNPC();
    // FUNCTION PC1.2.1 0x00526A70 XB1.2.1 0x82272078 PC1.2 0x00526A20 PC1.1 0x0051B8B0 PC1.0 0x0051BCC0 XB1.0 ?.
    virtual ~TESNPC();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005255A0 XB1.2.1 0x82272208 PC1.2 0x00525550 PC1.1 0x0051AFC0 PC1.0 0x0051B3D0 XB1.0 ?.
    virtual void InitializeData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00521DA0 XB1.2.1 0x82272430 PC1.2 0x00521FD0 PC1.1 0x00517630 PC1.0 0x00517BE0 XB1.0 ?.
    virtual void ClearData();
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00527E40 XB1.2.1 0x82272FC8 PC1.2 0x00527B70 PC1.1 0x0051DB80 PC1.0 0x0051DFA0 XB1.0 ?.
    virtual bool Load(TESFile* apFile);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00525790 XB1.2.1 0x82272B18 PC1.2 0x00525740 PC1.1 0x0051B180 PC1.0 0x0051B590 XB1.0 ?.
    virtual void Save();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00521ED0 XB1.2.1 0x82273B80 PC1.2 0x00522100 PC1.1 0x00516920 PC1.0 0x00516EB0 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00522040 XB1.2.1 0x82273CA0 PC1.2 0x00522270 PC1.1 0x00516A70 PC1.0 0x00517000 XB1.0 ?.
    virtual bool Compare(TESForm* form);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00524660 XB1.2.1 0x822770F8 PC1.2 0x00524640 PC1.1 0x005187D0 PC1.0 0x00518F10 XB1.0 ?.
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, bool abIdFlag, TESBoundObject* apObjecttoGet, SInt32 aicount);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00521A10 XB1.2.1 0x822724D0 PC1.2 0x00521C40 PC1.1 0x00516900 PC1.0 0x00516E90 XB1.0 ?.
    FaceGenData* GetOffsetFaceCoord();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00521E40 XB1.2.1 0x8234CBF8 PC1.2 0x00522070 PC1.1 0x005176D0 PC1.0 0x00517C80 XB1.0 ?.
    void ResetFaceCoord();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005227A0 XB1.2.1 0x82274698 PC1.2 0x005229D0 PC1.1 0x00517980 PC1.0 0x005180C0 XB1.0 ?.
    void InitDefaultWorn(TESObjectREFR* apRef, bool abArmor, bool abWeapon, bool abOnlyifClothes, bool abAllowChanges);
    // Builds the 3D of a placed NPC and attaches its skin info.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00521A40 XB1.2.1 0x822753C0 PC1.2 0x00521C70 PC1.1 0x005170D0 PC1.0 0x00517660 XB1.0 ?.
    virtual NiAVObject* Clone3D(TESObjectREFR* ref);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00521BD0 XB1.2.1 ? PC1.2 0x00521E00 PC1.1 0x005173F0 PC1.0 0x005179F0 XB1.0 ?.
    virtual void Revert(UInt32 arg);                                    // 18
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00526C50 XB1.2.1 0x8227B540 PC1.2 0x00526C00 PC1.1 0x0051BA30 PC1.0 0x0051BE50 XB1.0 ?.
    virtual bool GetAllowCorpseCheck();                                 // 24:05
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00523F00 XB1.2.1 0x82272AB8 PC1.2 0x00523EE0 PC1.1 0x00517760 PC1.0 0x00517D10 XB1.0 ?.
    virtual const char* GetModel() const;                                     // AC:05
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00521B30 XB1.2.1 0x82277070 PC1.2 0x00521D60 PC1.1 0x005172F0 PC1.0 0x00517880 XB1.0 ?.
    virtual TESCombatStyle* GetCombatStyle();                           // 48
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00521B40 XB1.2.1 0x82277078 PC1.2 0x00521D70 PC1.1 0x00517300 PC1.0 0x00517890 XB1.0 ?.
    virtual void SetCombatStyle(TESCombatStyle* style);                 // 49

    // Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESClass* GetClass() { return pCl; }

protected:
    NPC_DATA data;                    // EC. Name src: OR PDB
    TESClass* pCl;                    // 104. Name src: OR PDB
    FR2MatrixVTC<float> RaceFaceOffsetCoord[2][2]; // 108. Name src: OR PDB
    FR2MatrixVTC<float> VampireFaceOffsetCoord[2][2]; // 168. Name src: OR PDB
    TESHair* pHair;                  // 1C8. Name src: OR PDB
    float fHairLength;               // 1CC. Name src: OR PDB
    TESEyes* pEyeColor;                  // 1D0. Name src: OR PDB
    NiPointer<BSFaceGenNiNode> spHeadBiped;      // 1D4. Name src: OR PDB
    NiPointer<BSFaceGenNiNode> spHeadSkinned;    // 1D8. Name src: OR PDB
    NiPointer<NiTexture> spBodyModTexture;       // 1DC. Name src: OR PDB
    UInt16 sLastRaceFaceNum;                  // 1E0. Name src: OR PDB
public:
    UInt8 pad1E2[2];                // 1E2. Name src: inferred
protected:
    TESCombatStyle* pCombatStyle;    // 1E4 null when the default style is used. Name src: OR PDB
    UInt32 iHairColor;               // 1E8 RGBA. Name src: OR PDB
    UInt32 iFileOffset;                  // 1EC. Name src: OR PDB
    NiTArray<FaceGenUndo*> FaceGenUndoStates; // 1F0. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0051CD20 XB1.2.1 ? PC1.2 F0x0051CF80 PC1.1 F0x00511B70 PC1.0 F0x0051BE40 XB1.0 ?.
    virtual bool GetNoPersuasion() { return (TESActorBaseData::actorData.iActorBaseFlags & (1 << 15)) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetHairLength() { return this->fHairLength; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetHairColor() { return this->iHairColor; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESHair* GetHair() const { return pHair; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESEyes* GetEyeColor() const { return pEyeColor; }
#ifdef VIBLIVION
    friend struct FgDebugAccess;
    static float FgReadVampAnim(BSFaceGenNiNode* apHead);
#endif
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00405CE0 XB1.2.1 0x8211B880 PC1.2 0x00405CB0 PC1.1 0x00405650 PC1.0 0x004055F0 XB1.0 ?.
inline void TESNPC::ClearHead()
{
    spHeadBiped = 0;
    spHeadSkinned = spHeadBiped;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00526C50 XB1.2.1 0x8227B540 PC1.2 0x00526C00 PC1.1 0x0051BA30 PC1.0 0x0051BE50 XB1.0 ?.
inline bool TESNPC::GetAllowCorpseCheck()
{
    return TESActorBaseData::GetFlagBit(20);
}

extern const char* sexName[2];

#ifdef VIBLIVION
// Opt-in FaceGen/vampirism precision & vertex diff logger (set VIBLIVION_FACEGEN_DEBUG=1).
bool FaceGenDebug_Enabled();
bool FaceGenDebug_Enter(TESNPC* apNpc, const char* apTag, float afArg);
void FaceGenDebug_Leave(TESNPC* apNpc, const char* apTag, float afArg);
void FaceGenDebug_Note(const char* apTag, const char* apDetail);
void FaceGenDebug_RecordAgeOp(float afOldGeo, float afOldTex, SInt32 aiArgAge, float afRawNewTex, float afClampedGeo, float afClampedTex);
void FaceGenDebug_RecordAgeTrunc(float afBaseAge, float afTargetAge, SInt32 aiTruncAge);
struct FaceGenDebugScope
{
    TESNPC* pNpc;
    const char* pTag;
    float fArg;
    bool bActive;
    FaceGenDebugScope(TESNPC* apNpc, const char* apTag, float afArg)
        : pNpc(apNpc), pTag(apTag), fArg(afArg), bActive(false)
    {
        if (FaceGenDebug_Enabled())
            bActive = FaceGenDebug_Enter(pNpc, pTag, fArg);
    }
    ~FaceGenDebugScope()
    {
        if (bActive)
            FaceGenDebug_Leave(pNpc, pTag, fArg);
    }
};
#endif

#endif
