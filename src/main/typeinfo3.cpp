// type_info functions for classes whose bases retail saw without a key function: stand-in declarations only.

class GameObject {
    virtual void key();
};
class AutoObject : public GameObject {};
class AutoProp : public AutoObject {};
class AutoPropLP : public AutoProp {
    virtual void key();
};
class WorldPart : public GameObject {};
class DoorSecret : public WorldPart {
    virtual void key();
};
class Skill {
    virtual void v() {}
};
class SkillBlunt : public Skill {
    virtual void key();
};
class DustDevil : public GameObject {};
class SpawnMummy : public DustDevil {
    virtual void key();
};
class VIFlatFile {
    virtual void key();
};
class VIResource {
    virtual void key();
};
class VIWnd {
    virtual void key();
};
class VIWndCombo : public VIWnd {
    virtual void key();
};
class VIWndLegal : public VIWnd {
    virtual void key();
};
class VIWndMcErr : public VIWnd {
    virtual void key();
};
class AutoChest : public AutoObject {};
class AutoChestLP : public AutoChest {
    virtual void key();
};
class FloorSwitch : public WorldPart {
    virtual void key();
};
class Vehicle : public GameObject {
    virtual void key();
};
class LavaVehicle : public Vehicle {
    virtual void key();
};
class Spell {
    virtual void v() {}
};
class SpellCharge : public Spell {
    virtual void key();
};
class VIGUIObject {
    virtual void key();
};
class VIGUIText : public VIGUIObject {
    virtual void key();
};
class VIGUIButton : public VIGUIText {
    virtual void key();
};
class VIGUIPage {
    virtual void key();
};
class VIGUIDialog : public VIGUIPage {
    virtual void key();
};
class VISprite : public VIResource {
    virtual void key();
};
class VILODSprite : public VISprite {
    virtual void key();
};
class VIWndSplash : public VIWnd {
    virtual void key();
};
class Projectile : public GameObject {};
class DummyDamager : public Projectile {
    virtual void key();
};
class FallPlatform : public WorldPart {
    virtual void key();
};
class Prop : public GameObject {};
class ParticleProp : public Prop {
    virtual void key();
};
class SpellBlessed : public Spell {
    virtual void key();
};
class SpellCyclone : public Spell {
    virtual void key();
};
class SpellHealing : public Spell {
    virtual void key();
};
class VINameSprite : public VISprite {
    virtual void key();
};
class VIPointLight : public VISprite {
    virtual void key();
};
class VISceneQuery {
    virtual void key();
};
class VISkinSprite : public VISprite {
    virtual void key();
};
class VIWndConnect : public VIWnd {
    virtual void key();
};
class VIWndMessage : public VIWnd {
    virtual void key();
};
class VIWndOptions : public VIWnd {
    virtual void key();
};
class VIWndPatcher : public VIWnd {
    virtual void key();
};
class AutoContainer : public AutoObject {
    virtual void key();
};
class PhProp : public Prop {};
class LooseIceChunk : public PhProp {
    virtual void key();
};
class MissileWeapon : public Projectile {
    virtual void key();
};
class SkillSlashing : public Skill {
    virtual void key();
};
class VIActorFilter {
    virtual void key();
};
class VIFloraSprite : public VISprite {
    virtual void key();
};
class VIGUIComboBox : public VIGUIText {
    virtual void key();
};
class VIGroupSprite : public VISprite {
    virtual void key();
};
class VIPointSprite : public VISprite {
    virtual void key();
};
class VISceneFilter {
    virtual void key();
};
class VISoundSprite : public VISprite {
    virtual void key();
};
class VIEnvRay {
    virtual void v() {}
};
class VITransEnvRay : public VIEnvRay {
    virtual void key();
};
class WeatherFilter : public VISceneFilter {
    virtual void key();
};
class VIGUIDataModel {
    virtual void key();
};
class VISimpleSprite : public VISprite {
    virtual void key();
};
class AnimatedMissile : public Projectile {
    virtual void key();
};
class SpellConeOfFire : public Spell {
    virtual void key();
};
class SpellFireFlares : public Spell {
    virtual void key();
};
class SpellHolyShield : public Spell {
    virtual void key();
};
class SpellShieldBash : public Spell {
    virtual void key();
};
class SpellWizardBeam : public Spell {
    virtual void key();
};
class VIWindowManager : public VIWnd {
    virtual void key();
};
class SpellColdWeapons : public Spell {
    virtual void key();
};
class SpellConeOfFrost : public Spell {
    virtual void key();
};
class SpellCriticalHit : public Spell {
    virtual void key();
};
class SpellFireWeapons : public Spell {
    virtual void key();
};
class VIParticleSprite : public VISprite {
    virtual void key();
};
class VIWndReadMessage : public VIWnd {
    virtual void key();
};
class SkillResistPoison : public Skill {
    virtual void key();
};
class SpellConvertEnemy : public Spell {
    virtual void key();
};
class SpellDiseaseTrail : public Spell {
    virtual void key();
};
class SpellMinorHealing : public Spell {
    virtual void key();
};
class SpellUndeadShield : public Spell {
    virtual void key();
};
class VIGUIToggleButton : public VIGUIObject {
    virtual void key();
};
class VIWalkFloorFilter : public VISceneFilter {
    virtual void key();
};
class VIWndStationLogin : public VIWnd {
    virtual void key();
};
class FrostStormIceChunk : public PhProp {
    virtual void key();
};
class SpellAncestralCall : public Spell {
    virtual void key();
};
class SpellConvertUndead : public Spell {
    virtual void key();
};
class SpellDiseaseEffect : public Spell {
    virtual void key();
};
class SpellDiseaseShield : public Spell {
    virtual void key();
};
class SpellHammerOfWrath : public Spell {
    virtual void key();
};
class VIGUISelectionGrid {
    virtual void key();
};
class VIWalkCameraFilter : public VISceneFilter {
    virtual void key();
};
class SpellSummonSkeleton : public Spell {
    virtual void key();
};
class VIRadialFloraFilter : public VIActorFilter {
    virtual void key();
};
class VIStreamAudioSprite : public VISprite {
    virtual void key();
};
class TcpConnectionHandler {
    virtual void key();
};
class VIEffectVolumeSprite : public VISprite {
    virtual void key();
};
class VIGUIStringDataModel : public VIGUIDataModel {
    virtual void key();
};
class VIGUIToggleDataModel : public VIGUIDataModel {
    virtual void key();
};
class VIWndGenericRenderer : public VIWnd {
    virtual void key();
};
class SpellLightningWeapons : public Spell {
    virtual void key();
};
class VISceneOutdoorsFilter : public VISceneFilter {
    virtual void key();
};
class SpellPlanarSteelEffect : public Spell {
    virtual void key();
};
class SpellRangerCriticalHit : public Spell {
    virtual void key();
};
class SpellSecondaryUndeadShield : public Spell {
    virtual void key();
};
class Root : public Projectile {
    virtual void key();
};
class VISound : public VIResource {
    virtual void key();
};
class VIXm : public VISound {
    virtual void key();
};
class PhIce : public PhProp {
    virtual void key();
};
class Sparks : public Projectile {
    virtual void key();
};
class Switch : public WorldPart {
    virtual void key();
};
class VIWave : public VISound {
    virtual void key();
};
class Creature : public GameObject {
    virtual void key();
};
class FireBeetle : public Creature {};
class FireFly : public FireBeetle {
    virtual void key();
};
class IceBall : public Projectile {
    virtual void key();
};
class OniBall : public Projectile {
    virtual void key();
};
class GutChunk : public PhProp {
    virtual void key();
};
class HolyBolt : public Projectile {
    virtual void key();
};
class ItemProp : public Prop {
    virtual void key();
};
class LostSoul : public Projectile {
    virtual void key();
};
class RollDoor : public WorldPart {
    virtual void key();
};
class DoorSwing : public WorldPart {
    virtual void key();
};
class Encryptor {
    virtual void key();
};
class SpellBash : public Spell {
    virtual void key();
};
class VIHSprite : public VISprite {
    virtual void key();
};
class VICSprite : public VIHSprite {
    virtual void key();
};
class VIWndDnas : public VIWnd {
    virtual void key();
};
class VIWndEdit : public VIWnd {
    virtual void key();
};
class VIWndEula : public VIWnd {
    virtual void key();
};

void LavaVehicle::key() {}
void VIGUIButton::key() {}
void VILODSprite::key() {}
void VINameSprite::key() {}
void VIPointLight::key() {}
void VISkinSprite::key() {}
void VIFloraSprite::key() {}
void VIGUIComboBox::key() {}
void VIGroupSprite::key() {}
void VIPointSprite::key() {}
void VISoundSprite::key() {}
void VISimpleSprite::key() {}
void VIParticleSprite::key() {}
void VIStreamAudioSprite::key() {}
void VIEffectVolumeSprite::key() {}
void VIXm::key() {}
void VIWave::key() {}
void VICSprite::key() {}
void VIHSprite::key() {}
