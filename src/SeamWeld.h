// Runtime descending vertex-normal seam welding for NPC and player body parts.
#ifndef VIBLIVION_SEAMWELD_H
#define VIBLIVION_SEAMWELD_H

#ifdef VIBLIVION

class TESObjectREFR;

namespace SeamWeld
{
void FixNPCNormals(TESObjectREFR* apRef);
void ClearCache();
}  // namespace SeamWeld

#endif
#endif
