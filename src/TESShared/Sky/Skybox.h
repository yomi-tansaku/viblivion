#ifndef TESSHARED_SKY_SKYBOX_H
#define TESSHARED_SKY_SKYBOX_H

class NiNode;
class NiPoint3;
class TESObjectCELL;

namespace Skybox
{
    // Checks the current interior cell for a SkyboxMarker reference and loads
    // its 6-sided skybox into apSkyRoot whenever the cell changes. Cleans up on null or exterior.
    void UpdateForCell(TESObjectCELL* apInteriorCell, NiNode* apSkyRoot);

    // Centers the active skybox node on the camera's world position (compensating for parent translation).
    void UpdatePosition(const NiPoint3& akCameraPos);

    // Returns true while a skybox node is loaded and active for apCell.
    bool IsActiveForCell(TESObjectCELL* apCell);

    // Detaches and releases the active skybox node and resets cached cell state.
    void Shutdown();
}

#endif // TESSHARED_SKY_SKYBOX_H
