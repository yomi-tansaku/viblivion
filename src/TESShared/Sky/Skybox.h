#ifndef TESSHARED_SKY_SKYBOX_H
#define TESSHARED_SKY_SKYBOX_H

class TESObjectCELL;

namespace Skybox
{
    // Checks the current interior cell for a SkyboxMarker reference and loads
    // its 6-sided skybox whenever the cell changes. Cleans up on null or exterior.
    void UpdateForCell(TESObjectCELL* apInteriorCell);

    // Returns true while a skybox node is loaded and active for apCell.
    bool IsActiveForCell(TESObjectCELL* apCell);

    // Detaches and releases the active skybox node and resets cached cell state.
    void Shutdown();
}

#endif // TESSHARED_SKY_SKYBOX_H
