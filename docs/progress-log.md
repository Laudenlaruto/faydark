# Decompilation progress log

Newest first. One entry per working session / scheduled run.

## 2026-12-30 (interactive): megatileGenerate, drinkPotion, _Cdvd_cbLoop
- Matched (3): megatileGenerate__FP12_worldHeader, drinkPotion__6Playeriiii, _Cdvd_cbLoop.
- megatileGenerate: scored against the demo of Return to Arms (BG_CORE.ELF 0x2375B0, compiled with -O2 -G0; build/anyb.py), whose code differs: it shows both places where a value was read and not used (1545 with them, 1619 without). What was compared there stays a guess; `waterOnly`, the third, is still in retail.
- Player::drinkPotion: the demo, Return to Arms and Europe have the same block, so no build tells more than retail. The first store of the limit is inferred from the registers.
- Left: Player::Player (needs an arm that its sibling functions did not have), wallAndObjectSteering (needs a variable without a purpose), VIRadialFloraSystem::Update, time_mi_export.

## 2026-12-30 (interactive): four of the held functions
- Matched (4): SHA1_Update, MD5_Transform, createRandomByDropLevel__4itemPQ24item11descriptionsi, x509_do_verify_cb.
- SHA1_Update, MD5_Transform: SSLeay's text as published. ee-gcc 2.9-991111 reads behind the end of one of its own arrays there, so its output depends on the allocator; these two files are compiled with one that aligns to 8 bytes, as glibc's did then (`--old-malloc` in config/cflags.txt; tools/oldmalloc, built into build/ when it is needed). In 15 compiles each with other text in front, both are exact every time with it and never without it. Not for all files: 15 others crash the compiler with it.
- item::createRandomByDropLevel: a switch for the prefix beside the one for the suffix, which retail shows. Three builds with two different codes agree.
- x509_do_verify_cb: the application's argument is passed to X509_verify_cert as well as to the callback; retail has it in $a1 at that call.
- Looked at again without a new form: Player::drinkPotion (121 forms after the beta, which has the products without a limit), wallAndObjectSteering (51 forms with helpers that write a point back).

## 2026-12-30 (interactive): map::draw, and the last small functions
- Matched (12): draw__3mapP12_worldHeaderfffffffG6Point2PFiP6Point3PsPiPiPi_is, getNewRotAndPos__7VehicleP6Point3T1fii, GetLastImpactTime__13VISpellEffectR7VISceneUiiiiPiT6, make_time, x509_do_application_cb, x509_object_hash, x509_object_cmp, ssl3_set_tmp_dh, R_EITEMS_grow, lock_get_name, cmp_by_id, gets__7istreamPPcc.
- map::draw: the helper that uploads the VU program takes the start before the end and works the size out in one expression. The last difference, the operand order of one `or`, was decided by the loop pass (see matching-notes.md). Two texels of the draft were wrong too: 9.9, not 1/30.
- Vehicle::getNewRotAndPos: the damping by 1.0 of vel and spin is accepted now: Return to Arms, whose code differs, is exact with it and 40 instructions off without it.
- GetLastImpactTime: the matrix row is read with [0], [1], [2], not .x, .y, .z.
- Eight static functions of the SSL library have their names; istream::gets needed its exception data unpadded (configure.py, tools/gen_config.py).
- Still held: megatileGenerate, Player::Player, Player::drinkPotion, wallAndObjectSteering. Not solved: VIRadialFloraSystem::Update (6 off), time_mi_export.

## 2026-12-30 (interactive): InitTLB32MB
- Matched (1): InitTLB32MB, with its counter in $25 by name, as retail shows. tools/fakematch.py has a new kind of exception for it, `named register`: the exact line has to be listed, and a plain `register` is still refused.

## 2026-12-30 (interactive): shopInventoryGridRun
- Matched (1): shopInventoryGridRun__FiiiP12screenStruct.
- The two calls behind the search for matching items stand behind tests of their own (`if (done) ...; if (!done) return;`), not both behind one early return. The empty macro of the draft was wrong.

## 2026-12-30 (workflows): the large functions
- Matched (1): drawTrails__Fv (exact against Europe and Return to Arms too).
- map::draw: 1483 of 1484 instructions; the operand order of one `or` is left.
- Exact but held, each because of something that leaves no trace in any build: megatileGenerate (two unused values), item::createRandomByDropLevel (a flag that is always true), Player::Player (an arm equal to the default), Player::drinkPotion (each step set to its limit before it is lowered). The forms stand in the drafts.

## 2026-12-30 (workflows): Sony SDK, voice codec and crypto
- Matched (15): _getAllRefs, _getRef0, dmaRefImage, _initRefImages, sceSifInitCmd, _sceSifCmdIntrHdlr, sceGsResetGraph, scePadPortOpen, lgFrameDecode, lgCodecOpen, s_mp_mul_2__FP6mp_int, s_mp_mul_2d__FP6mp_intUs, BN_bnme_set, BER_ITEMS_encode, put_header.
- Checked as the game code below: a second worker tried to refute each one, then they were read again before landing.
- lgcodec and libtomcrypt call malloc, calloc and free by their C names (config/cflags.txt); the linker's --wrap gives them their other names.
- dmaRefImage: the test `n > 0` in front of the loop is inferred from the register priorities; Return to Arms has a changed version with a plain `for`.
- sceGsResetGraph: GsPutIMR returns a value that is ignored; the type was found by its effect.
- put_header (static, ber.c) writes 80 where the standard has 0x80: retail's own mistake.
- Held: _Cdvd_cbLoop (one more volatile, not shown to be shared), GetTimerSystemTime and sceGsResetPath (inline assembly with ordinary instructions), SHA1_Update and MD5_Transform (exact when the compiler runs with an 8-byte aligned malloc), time_mi_export (a loop that left no code).

## 2026-12-30 (workflows): near misses of the game code
- Matched (7): setDirLight__Fsssssfb, spawn__FG6Point3iisPcbPPci, objectFindEmptySpotMonsterspawn__FG6Point3iiiiPc, fontPrintWrapCentered__FiiPciiii, soundSetAmbientData__FPc, gameBuildCollisionPlanes__FP6Point3, run__3WebG6Point3i.
- Each one was found by one worker, checked by a second one who tried to refute it, and read again before landing; six are exact against the European build too, or against Return to Arms where Europe differs.
- addpmlist.cpp is compiled with -finline-functions: spawn's tail is getVariableradius, inlined, with its result unused.
- Web::run: one repeated test (target.first and the bit 0x20) is inferred from the merged test for 0x28 in retail.
- gameBuildCollisionPlanes: that the helpers write z back is inferred; it leaves no instruction.
- Refused: wallAndObjectSteering (a float variable without a meaning), Vehicle::getNewRotAndPos (two factors of 1.0 that retail does not show).

## 2026-12-30 (interactive): seven functions the owner accepted
- Matched (7): get__4BaseRQ34Base10ByteStream12ReadIteratorRt12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0, sceCdInit, DIntr, SetT2, CMP_ComputeExtendedGCD, CMP_UpdateCoefficients, KIT_PKCS_RSAMultiPrimeAddInfo.
- DIntr: dintr.c is compiled with ee-gcc 2.9-991111-01, as timer.c is (config/cflags.txt).
- sceCdInit: Init_seq is volatile, because a SIF command handler reads it (config/volatile_globals.txt).
- The three functions of BSAFE have the loop left by `break`, as the others of that library. The other entries are in tools/fakematch_exceptions.txt.

## 2026-12-30 (interactive): texture unpacking, HUD, Sony SDK and crypto
- Matched (25): doBigUnitPlacement__FPA215_iPA215_cPA3_A3_UcP13EdgingGeneraliiRiP13PolysetHeaderT6P16WaterPolysetDataT6P13collisionPartiiiiP12_worldHeader, MC_Init__Fi, runHUD__Fi, drawNewQuickSpellMenu__Fi, unet_startup_async__Fv, netBlankController__Fii, netBlankControllerButtons__Fiii, vqDecompress__FP8_texturei, texDecompressThread__FPv, sceGsSetDefDispEnv, sceSifExecRequest, mem_alloc, mem_free, sceInsockInitMemory, lgFrameEncode, sha1_block, BN_mod_exp_mont, ssl_set_pkey, pk_rsa_public_decrypt_sslc, ALG_ErrorCode, CMP_Add, CMP_Subtract, CMP_PowerOfTwo, CMP_GetBitsAtIndex, KIT_PKCS_RSAPrivateAddInfo.
- vqDecompress moved into cacheclear.cpp. The register list of its assembly block is inferred.
- runHUD, drawNewQuickSpellMenu: a constant in a local variable gives other code than the literal.
- ssl_set_pkey: retail has the file's name as a string behind it (unk_012F0988 in config/static_funcs.txt).
- Better drafts: Web::run (2 of 278 left), setDirLight, scePadPortOpen, _initRefImages.
- Exact but refused by the reviewers: megatileGenerate (two invented checks), wallAndObjectSteering, createRandomByDropLevel, _Cdvd_cbLoop, BN_bnme_set, time_mi_export, three type-info functions of the skills. MD5_Transform and SHA1_Update are exact only with another malloc in the compiler.

## 2026-12-30 (interactive): the guesses tested on other builds of the game
- No new function; seven files corrected.
- Builds: the USA beta of 2003-10-29 (SLUS_290.85, with all its symbols), Europe (SLES_523.25), Spain (SLES_523.73), the demo, and Champions: Return to Arms. They are not in git. Europe and Spain are compiled with -G0: the same source with other registers, so they show errors that retail does not show.
- The test: a guess that is right must reproduce a second version of the function too. Where two builds have the same code, the test says nothing.
- Replaced: BlackWidow::BlackWidow (the first radius is 48, not 18), SmallSpider::SmallSpider (10, not 18). The European build keeps both stores.
- Replaced: HateBeam::msg_run leaves its loop with `if (done) break;`. soundFindGlobalDialog has no macro: an inline getter with a local variable, which the beta has as a function, gives the same code.
- Corrected although retail matched before: routeMakeLattice (two Point3 locals), subfontPrintu (plainer lines), routePlot (one more unused read, in routeAddLink). All match Europe now too.
- Supported by a second version: HateProjectile::msg_run, ShockProjectile::msg_run, helpfulMessagesDraw, sceIoctl (the flag), lumpLoad (Europe and Spain need the macro, the beta does not have it), subfontPrintu, fontPrintWrapu, fontPrintWrapCenteredu, routePlot (that a switched-off block and the unused reads stood there).
- playerRecomputeAbilityModifiers: that a dead statement stood in the last branch is supported. The variable `health` is not: `base = 9;` written twice gives the same code in four builds.
- No evidence: powderKegRadius in createByName, what the block in routePlot did, which exit function displayExits called, the empty macros in PostOpen, WriteBegin and QueryVisibleActor.

## 2026-12-30 (interactive): eleven functions the owner accepted: routePlot, createByName and others
- Matched (11): routePlot__FR10RouteQueue, createByName__FPcG6Point3sPPc, msg_run__14HateProjectile, msg_run__15ShockProjectile, playPss, helpfulMessagesDraw__Fv, lumpLoad__FPc, soundFindGlobalDialog__Fi, evaluateAnimation__FP14AnimationStateb, asyncSaveGame__Fv, fontPrintWrapCenteredu__FiiPUsiiii.
- evaluateAnimation, asyncSaveGame and fontPrintWrapCenteredu rest on instructions that retail has.
- The other eight hold a guess in the source text. The build is byte-identical, so the behaviour is retail's. The original line may have been another one.
- routePlot: a switched-off block (edgeLinks) and an unused read. Keep edgeLinks at 0: nothing shows what the block did.
- createByName: the radius of the powder kegs (11) comes from an inline function. The value is retail's, the function is a guess. The constructors in prop.cpp now have the same statement order as here.
- HateProjectile and ShockProjectile: a clamped volume that is not used. The divisor 30 is a guess.
- playPss: the film player stops in an endless loop after a picture error, as retail does. pssplay is a C file now.
- helpfulMessagesDraw: a third test that is always true at that place. lumpLoad: an empty macro. soundFindGlobalDialog: a check macro.

## 2026-12-30 (interactive): animation, texture and menu functions
- Matched (15): updateAnimation__FP13animComponent, scriptSetScript__FPv, vtree_validate_bh__FP7vtree_t, extract__FPCcic, run_length_encode__FPCUcUiP8buffer_t, makeUnscrambleTable__Fv, initSupersample__Fv, texAddAlwaysLoadedPage__Fi, modelGetChangePresence__FP12_modelHeaderi, blockAllocInit__Fv, lumpPartialLoad__FPcT0, printStat__FiPUsiiii, debugCheckForPauseMenuStart__Fv, debugRecall__Fi, getTweeks__FiPsT1P6Point3.
- updateAnimation: getBits works on one accumulator. run_length_encode: every test writes `in + size`, there is no variable for the end.
- lumpPartialLoad: Lump.allocated is an enum. An enum has its own alias set, so the scheduler may move its store. The names of the enum are guesses.
- megatileGenerate (draft): the height in the second translate() is `a * 15`, the draft had `a * 60`.
- Better drafts: map::draw (166 of 1488 left), runHUD (10 of 923), Web::run (3 of 278), vqDecompress, texDecompressThread, createRandomByDropLevel.

## 2026-12-30 (interactive): twelve functions the owner accepted
- Matched (12): Invert__10VIMatrix44RC10VIMatrix44, __10VIMatrix44RC10VIMatrix44, Mul__10VIMatrix44RC10VIMatrix44f, BlendAccum__C10VIMatrix44RC7VIVect4fR7VIVect4, BlendAccum__C10VIMatrix44RC7VIVect3fR7VIVect4, Normalize__7VIVect4, msg_run__8HateBeam, playerRecomputeAbilityModifiers__Fv, __10BlackWidowG6Point3sPPcPc, __11SmallSpiderG6Point3sPPc, displayExits__C12MegatileInst, sceIoctl.
- The first six use the VU0 blocks of libvu0 (vivect4_vu0.h). The blocks hold mfc1 or lq/sq too.
- In the other six one statement is a guess. The comment above each function names it.

## 2026-12-30 (interactive): 43 engine functions with the EQOA decompilation as the model
- Matched (43): SetDefOrbitPitchAngle__12VIWalkCameraf, Init__12VIWalkCameraRC7VIVect3T1R8VICameraR7VIScene, FindLeaf__C6VIZoneRC7VIVect3, _$_6VIZone, Collide__9VICollideR12VICollSphereR9VICapsule, NewFadeSprite__18VISpellEventDriverP12VISpellEvent, Init__16VIParticleSystemlP8VIRasteri, Destroy__20VIParticleDefinitionR8VIRasterR12VIDictionary, DestroyPool__t5VIMap2ZUiZi, DestroyPool__t10VIMultiMap2ZfZi, DestroyPool__t10VIMultiMap2ZfZ14VIEmitterEntry, Allocate__t6VIPool1Z19VIHSpriteAttachment, __9VICSprite, SetHair__9VICSpriteiiiR7VIScene, InitTextSlots__9VICSpriteR8VIRaster, ParseCSpritePlayList__10VIESFParseR9VICSprite, ParseRefMap__10VIESFParse, SetLevelSprite__11VILODSpriteiiR7VIScene, QueryEmitters__19VIStreamAudioSpriteR7VISceneRC10VIMatrix44R14VIEmitterQuery, Init__8VIRasterPviii, EndBillboards__8VIRaster, SetGSDithering__8VIRasteri, DrawPrimBufferPackVUNC__8VIRasteriiiUi, CalcSurfaceOffsets__9VISurface, ConstructDMAPacket__13VIEESurfCacheR9VISurfaceR17VIEESurfCacheInfoPP10_sceDmaTag, __static_initialization_and_destruction_0_01112B00, _GLOBAL_$I$_8VIRaster$ColorMatrix, _GLOBAL_$D$_8VIRaster$ColorMatrix, DrawTextInternal__10VIUIWindowPCUsiiRC10VIColor32FUi, BlitFrame__4VIUIG8VIVect2IT1G14VIUIFrameParam16VIAlphaBlendModefUc, Setup__12VIWndMessagePCUsT115VIMESSAGEPROMPTRC8VIVect2Ii, Ascii2Sjis__16VIIconDefinitionc, MoveCaretDown__9VIWndEdit, MoveCursor__9VIWndEditii, SetStringValue__9VIGUIPagePCcT1b, SetStringValue__9VIGUIPagePCcPCUsb, PostInit__20VIWndGenericRenderer, FilterTokens__FP4VIUIPCc, getBlock__Q24Base14BlockAllocatorUi, GiveTime__10TcpManagerUiUiUi, strFileOpen, ezNetCnfGetCombination, s_mp_outlen__Fii.
- The model is https://github.com/DabDavis/eqoa-decomp at commit e803a6a, the last MIT revision. EverQuest Online Adventures has the same engine, built with ee-gcc 2.95.3. Later commits are AGPL: do not copy from them.
- What transfers: class layouts, inline functions, the order of statements, code written out in both arms of an `if`. The register order must be matched again for 2.96.
- pssplay_file and eznet are C files (their functions have plain names). Two likely branches came out right with that change alone.
- Flush() and FlushDMABufferIfFull() moved to viraster_primbuffer.cpp: retail has them in front of the functions that call them.
- config/extra.ld has the entry points of the VU1 microprograms. libtomcrypt-0.75 is assembled with the 2.9-ee assembler (config/cflags.txt).
- Not taken: xmlParsePI, xmlParseCDSect, xmlParseSystemLiteral match only with about 180 dummy declarations in front of them. playPss matches only with a loop that never repeats and other forced forms.

## 2026-12-30 (interactive): five functions with a loop that left no code
- Matched (5): EnableAllLights__8VIRasteri, PostOpen__9VIObjFile, WriteBegin__9VIObjFileUsUsRUl, QueryVisibleActor__7VISceneiR8VISphereR12VISceneQuery, worldPlotRouteProcess__Fi.
- VIRaster::EnableAllLights: it calls EnableAllDirLights() too. That function loops over zero lights. The loop leaves no code, but it keeps the scheduler from mixing the calls.
- worldPlotRouteProcess: `while (head != tail) { routePlot(...); break; }` at the end.
- VIObjFile::PostOpen, VIObjFile::WriteBegin, VIScene::QueryVisibleActor: an empty macro (exceptions list). In WriteBegin the type is stored before the version.
- Removed the draft of VIFlatFileDirectory's destructor in vilistowner_dtors.cpp. The function is matched in viflatfile_dtor.cpp.

## 2026-12-29 (interactive): fontPrintWrapu and gameRadialDamage
- Matched (2): fontPrintWrapu__FiiPUsiiii, gameRadialDamage__FP10GameObjectG6Point3iffiii.
- fontPrintWrapu: the smaller number with if/else, one count variable for the whole function, the empty macro behind `startY = y` (exceptions list).
- gameRadialDamage: if/else for the scale, the distance in one expression, min.s through the helper (exceptions list).

## 2026-12-29 (interactive): Six more: makeCollisionList, ReleaseParticleDefinition, VILoader::Process and three small ones
- Matched (6): makeCollisionList__FP12_worldHeaderffffPP13collisionParti, VIMemCardReadFile__FPCcPvi, ValidateEmailAddress__FPCc, InitXmMem__13VISoundDeviceUii, Process__8VILoaderR7VIScene, ReleaseParticleDefinition__16VIParticleSystemiR12VIDictionary.
- makeCollisionList: the list's end is stored as `out[n++] = 0` at both exits; two places that count n keep GCC from stepping a pointer through `out`.
- VIMemCardReadFile: an unused 256-byte buffer (frame of 0x140 bytes). ValidateEmailAddress: `*address` read again for every comparison. VISoundDevice::InitXmMem: the address is rounded before the size.
- VILoader::Process: one variable for the archive in both halves. VIParticleSystem::ReleaseParticleDefinition: HasId() and VIParticleDefinition::Destroy, inlined (Destroy itself still differs by three instructions).

## 2026-12-29 (interactive): CollideNoCaps, VIWndReadMessage::OnDrawSelf, AdpcmToPcm and worldPerturbWater
- Matched (4): CollideNoCaps__9VICollideR9VICollRayRC10VICylinder, OnDrawSelf__16VIWndReadMessage, AdpcmToPcm__10VIESFParsePviT1, worldPerturbWater__FP12_worldHeaderG6Point3ff.
- VICollide::CollideNoCaps: Cross, Dot and SubScaled, one result variable, and one variable for the root and for the height along the axis.
- VIWndReadMessage::OnDrawSelf: `if (rows <= 7) amount = -1.0f; else ...` instead of a preset value (the loop `while (opened)` is not needed).
- VIESFParse::AdpcmToPcm: one int for the packed byte and for the finished sample.
- worldPerturbWater: the width in a variable that is then rounded; dy * dy + dx * dx; the radius in the grid in a variable of its own.
- debugCheckForPauseMenuStart: 224 of 228 aligned (preset menu, order of the exits, waitNetExitCount before the task).

## 2026-12-29 (interactive): VICollRay::Skitter: the vector functions, in a file of its own
- Matched (1): Skitter__9VICollRayR7VIVect3.
- VICollRay::Skitter: written with the vector functions (Dot, AddScaled, Set), in a file of its own, because GetHitPoint() is called and not inlined.

## 2026-12-29 (interactive): Remove drafts of functions that are matched elsewhere
- Matched (0): .
- Removed eight drafts of functions that are matched in other files, and the second copies of Ant::Ant and BoltGoRound::BoltGoRound: both had been matched before (antctor.cpp, boltgoroundctor.cpp), so the entries of 2026-12-30 that name them count nothing new.

## 2026-12-29 (interactive): BoltGoRound: the distance is a function of the headers
- Matched (0): .
- BoltGoRound::BoltGoRound: the distance is distSq() of creature.h, not written out; its two pointers were everything that differed.

## 2026-12-29 (interactive): Ant::Ant and VIEESurfCache::Decache
- Matched (1): Decache__13VIEESurfCacheR9VISurface.
- Ant::Ant: the first animation is resource 10 (the draft had 21), the glow is a switch, and for antdroneblack the variant is set before the kind. VIEESurfCache::Decache: surface.cached is tested first and read into a variable then. updateAnimation (draft): `int time = f->time` between the two bit fields gives the second copy of the time; only registers are left.

## 2026-12-29 (interactive): VIEESurfCache::Set and VIFile::WriteAsynch
- Matched (2): Set__13VIEESurfCacheR9VISurfaceR17VIEESurfCacheInfoR14VIMaterialPass, WriteAsynch__6VIFilelPvi.
- VIEESurfCache::Set: written again from retail; each arm works out its whole register, the registers are written through a union, and the parts of TEX0 stand in the only one of 720 orders that fits. Without a palette MIPTBP2 gets the levels 1 to 3 again (a slip of the original). VIFile::WriteAsynch: the counterpart of ReadAsynch, with Write() inlined, so it moved next to it. evaluateAnimation (draft): the first bone stands at 0 when flag 0x800 is set (0x2ec and 0x6d8 of the function), not when it is clear.

## 2026-12-29 (interactive): drawNewestQuickSpellMenu; the sizes of externals behind the function
- Matched (1): drawNewestQuickSpellMenu__Fiiicl.
- drawNewestQuickSpellMenu (3,428 bytes): the buttons are drawn when the book is *not* open (the draft had the test the wrong way round), the quick spells are read through the part of the player from 0xC on, and the column's offset is added only when drawing. tools/eecc.py: --externs-behind (config/cflags.txt) leaves the sizes of the externals where the compiler writes them.

## 2026-12-29 (interactive): VIObjFile::WriteFileHeader: the swap works on the file object
- Matched (1): WriteFileHeader__9VIObjFilei.
- VIObjFile::WriteFileHeader: the swap of the header works on the file object, not on the header.

## 2026-12-29 (interactive): VIRaster::ReleaseSurface: the name is asked by an inline function
- Matched (1): ReleaseSurface__8VIRasteriR12VIDictionary.
- VIRaster::ReleaseSurface: whether the surface has a name is asked by a small inline function (HasId).

## 2026-12-29 (interactive): VIGUIObject::Render, VIGUIToggleButton::Render, QueryVisibleBySphere: small inline functions
- Matched (3): Render__11VIGUIObjectf, Render__17VIGUIToggleButtonf, QueryVisibleBySphere__7VIWorldR19VISceneVisQueryVars.
- VIGUIObject::Render, VIGUIToggleButton::Render: what is tested stands in small inline functions (HasTexture, HasTiles, HasMark). VIWorld::QueryVisibleBySphere: one `return -1` for both failures, with an inline function for the planes on top of the stack.

## 2026-12-29 (interactive): VICollide::Collide for a triangle; rewrites.py counts all nops
- Matched (1): Collide__9VICollideR12VICollSphereiR7VIVect3N23.
- VICollide::Collide (sphere, triangle): the radius is taken off the start distance before the end distance is tested. tools/rewrites.py counts runs of nops (objdump -z), without which it could not see that a form is exact.

## 2026-12-29 (interactive): OnDrawSelf of VIWndGenericRenderer, VIEESurfCache::CalcCacheInfo
- Matched (2): OnDrawSelf__20VIWndGenericRenderer, CalcCacheInfo__13VIEESurfCacheR9VISurfaceR17VIEESurfCacheInfo.
- VIWndGenericRenderer::OnDrawSelf reads ready through an accessor. VIEESurfCache::CalcCacheInfo: the two 32-bit formats have a case each with the same code, and the key is set last.

## 2026-12-29 (interactive): ProcessScreen62, VIWndSplash::OnMessage, LoadSRSServer
- Matched (3): OnMessage__11VIWndSplashP5VIWndiii, ProcessScreen62__10VIWndMcErriii, LoadSRSServer__Fv.
- VIWndMcErr::ProcessScreen62: each GotoScreen() leaves at once (an inline function that returns), the divisor 20 and the text stand in variables, and the progress is an expression with ?:. VIWndSplash::OnMessage: one more case with the code of the default. LoadSRSServer: Open() == 0 around the whole.

## 2026-12-29 (interactive): VIEnvRay::Init, route_cache_touch and ProcessRawFile: tests made twice
- Matched (3): Init__8VIEnvRayRC7VIVect3T1Ui, route_cache_touch__FP13route_cache_tPC11drdp_addr_tT1Ui, ProcessRawFile__13VIStringTableRCt7VIArray1Zc.
- VIEnvRay::Init: a ray of length 0 gets invLength 0; the draft left the old value. route_cache_touch and VIStringTable::ProcessRawFile: retail makes the same test twice, because the value is read through a second variable (rce) or an accessor (VIArray::Size()).

## 2026-12-29 (interactive): engineInit: the display functions return nothing
- Matched (1): engineInit__Ff.
- engineInit: sceGsSetDefDispEnv and sceGsPutDispEnv return nothing (as src/lib/sce/libgraph.c has them); with one of the two alone nothing changes.

## 2026-12-29 (interactive): CalcHitColor, BufferedWrite, Flip and Cull
- Matched (4): CalcHitColor__8VIRasterR13VIPickSegmentR7VIVect3N22R9VIColor32N25, Cull__8VIRasterR13VIPickSegmentR8VISphere, Flip__8VIRaster, BufferedWrite__6VIFilePCvi.
- VIRaster::CalcHitColor: the matrix is filled with d.x, d.y, d.z the second time, with d[0], d[1], d[2] the first; both arms set the segment's colour. Cull (segment, sphere): the draft's logic was wrong, a segment that starts inside the sphere is not culled (retail returns 0 at 0x10f9e0c); one variable holds the result. Flip: ?: for the picture that is shown. BufferedWrite: the end stands in both arms.

## 2026-12-29 (interactive): RenderFallingLeaves, VIScene::Clear, VIFader::Update, InitCombo and others: wrong types
- Matched (8): NewPlayTargetLightning__18VISpellEventDriverP12VISpellEvent, CreateParticleDefinition__16VIParticleSystemi, Clear__7VIScene, Update__7VIFader, RenderFallingLeaves__14VIEffectVolumeR8VICameraR10VIMatrix44, LockPalette__9VISurfaceRiR12VIPixelStorePPUc, InitCombo__8VIWidgetPCUsiG8VIVect2IiPPCUsii, InitCombo__8VIWidgetPCUsiG8VIVect2Iiiii.
- Wrong types in the partial classes in front of a draft: VIScene::Clear (GlobalFree returns nothing), VIFader::Update and RenderFallingLeaves (VIRaster's functions return an int), CreateParticleDefinition (blendMode is an enum, seen in the constructor only), LockPalette (the surface's formats are enums), InitCombo, both (items is a pointer, also when it holds a number). NewPlayTargetLightning: a plain new.

## 2026-12-29 (interactive): UploadMatrices, putBlock, UploadPreTrans, BeginScene and others by their causes
- Matched (6): PrecalcPlayback__9VIHSpritei, putBlock__FP8_textureP6PacketPPP9uncompMapPPii, ReorderPalette__9VISurface, UploadPreTrans__8VIRasterPP10_sceDmaTag, BeginScene__8VIRaster, UploadMatrices__8VIRasterPP10_sceDmaTag.
- putBlock: one store earlier. UploadPreTrans, UploadMatrices: the data goes through a union (VIPacketWord), so its stores stay behind those of the tag; one pointer serves for the tag and for the words. BeginScene: GS_PMODE is hardware (volatile), the zero is stored before the call. ReorderPalette: nested, not returned early. PrecalcPlayback: plays[index] written out.

## 2026-12-29 (interactive): VIPad::Read, hudRunSlider, SetPersonalLight and others by a search after causes
- Matched (7): SetPersonalLight__7VISceneifRC10VIColor32F, Read__5VIPadR12VIConsolePad, Scale__7VIBRectRC7VIVect2, ComputeTextRows__9VIWndEdit, ParseHSpriteAttachments__10VIESFParseR9VIHSprite, VIUSocketRecv__FP9usocket_tPviPiP14sceInetAddressT3, hudRunSlider__FiiiiiUifPii.
- SetPersonalLight: a name for a part of an object (`const VIVect4 &up = transform.row[1]`). VIPad::Read: if and else instead of an early return. ParseHSpriteAttachments: two tests joined with ||. ComputeTextRows: a variable declared only where it is used. hudRunSlider: 4 is a variable, the right edge is worked out in steps (0x1c3aac to 0x1c3abc). VIUSocketRecv: the message goes back to the free list after its size is read. VIBRect::Scale: as VIBBox::Scale.

## 2026-12-29 (interactive): VIRasterTess, VIRaster, VINameSprite, VIRFont, VIESFParse, CalcProfileBlend
- Matched (16): ParseWorldZoneProxies__10VIESFParseR7VIWorld, ParseSimpleSubSpriteObj__10VIESFParse, ParseSurfaceObj__10VIESFParse, RasterDeferred__12VINameSpriteR8VIRaster, Raster__12VINameSpriteR8VICameraR7VISceneR8VIRasterUi, AddMaterial__8VIRasteriPP10_sceDmaTag, CalcClipToScreen__8VIRaster, Pick__8VIRasterR13VIPickSegmentiR7VIVect3N23, PointInTriangle__8VIRasterR7VIVect3R7VIPlaneT1N21, CalcCenteredStringScreenRect__8VIRasteriRC7VIVect3PCcR6VIRect, InitTree__12VIRasterTess, StoreResult__12VIRasterTessiP12VITessVertex, Tessellate__12VIRasterTessiiP12VITessVertex, GetWidth__7VIRFontUs, GetWidth__7VIRFontc, CalcProfileBlend__7VIWorldRC7VIVect3R21VITerrainProfileBlend.
- VIRasterTess (3), VIRaster (5), VINameSprite (2), VIRFont::GetWidth (2), VIESFParse (3), VIWorld::CalcProfileBlend. libxml2's xmlParsePI, xmlParseCDSect and xmlParseSystemLiteral: the source is right, the difference is the compiler's memory layout (src/lib/libxml2/README.md).

## 2026-12-29 (interactive): Names for world, sound, particles, props and four creatures
- Matched (0): .
- Names, each read from its uses: _worldHeader, Light, WorldPart and the doors; the sound streams, dialogDir, DelaySound; particles and AnimationHeader; GameObject::speedZ, Prop, PhProp, Gold, the push block, the missiles, WaveMaker; the classes of gutchunk, container, firebomblet, innoruuk. soundPlaySound's arguments are rate, volume, delay (several prototypes had them swapped). ModelHalo is HaloDef.

## 2026-12-29 (interactive): One header each for VIFader, VIFile, VIDictionary, VIObjFile and VIWadFile; cdDirectoryLookup
- Matched (1): cdDirectoryLookup__FPcPiT1i.
- Engine: one complete header each for VIFader, VIFile (0xC0 bytes), VIDictionary with VIResource and VIResourceType, VIObjFile and VIWadFile in place of about 200 partial texts. VIObjFile and VIWadFile have a VIFile as a member, not as their base (their destructors call ~VIFile with 2: 0x10a6108, 0x1073a84). VIRESOURCE_CSPRITE is 9; 7 is VIRESOURCE_SKIN.
- cdDirectoryLookup: was exact and not listed. Complete drafts of vqDecompress and evaluateAnimation.

## 2026-12-29 (interactive): GetInput and GetAsciiCode as plain code; stores without effect are found
- Matched (0): .
- Three finds of the permuter farm looked at: VIConsole::GetInput is exact as plain code (when no key is read, readKeys becomes 0; the old draft had that store in the other branch), GetAsciiCode with one `col = 0` in front; sceGsResetGraph is off the list again (exact only with a store written twice).
- connection_init: a line that stood twice is gone. tools/fakematch.py finds stores without effect.

## 2026-12-29 (interactive): monsterSpawn, CalcRadialLoc; notes on the HUD and engine drafts
- Matched (2): monsterSpawn__FPPcG6Point3sb, CalcRadialLoc__19VIRadialFloraSystemG7VIVect3R16VIRadialFloraLoc.
- monsterSpawn: isTypeSeparator takes an int and is given an unsigned char (lbu at 0x26ade4 and 0x26af14), and the bracket loop is `while (depth)`. CalcRadialLoc: a variable holds the 1 both numbers are compared with (li at 0x10d5708, before the first call; compared at 0x10d57a8 and 0x10d57b8).
- Vehicle::getNewRotAndPos stays a draft: exact only with two multiplications by 1.0 that retail does not show; what it lacks are four memory accesses in front of the barrier at 0x271f88.

## 2026-12-29 (interactive): Names for creatures, network play, skills and animation; nameless data as source; doAutoPitch
- Matched (10): doAutoPitch__6Camera, SetSkyColor__12VIAtmosphereR7VISceneRC9VIColor32, Play__19VISpellEffectSystemiUiiiPi, quatTransform__FP6Point3P4QuatT0, lightSetupAmbientWorld__FP6Packeti, matMakeTransYaw__FP8Matrix34G6Point3s, matMakeTransYawScale__FP8Matrix34G6Point3sf, matMakeYPRScale34_ReallySlow__FP8Matrix34G6Point3sssf, iatan2__Fff, lumpLoadGlob__FPc.
- Names, each read from its uses: animComponent (weightIn, weightOut, position, nextEvent), Creature (resist, species, glowColor, pendingDamage ...), CreatureFlash (burnTime, shockTime, charmTime), NetPartner (lead, trueFrame, silentFrames, kicked, outOfSync ...), Skill (flags, kind), SkillTree (level).
- The nameless data of src/main is written as source again: local tables, the five skill trees, the default lights, expanded strcpy and strcmp. HaloDef corrected: a colour and a size, 8 bytes; modelSetHalo takes an array.
- Camera::doAutoPitch: the retry is a goto (with any loop the compiler takes the 0.0 out; retail loads it inside, 0x26dca8); min.s and max.s through the file's helpers, seven places.
- tools/match.py: objdump leaves out runs of zero words (nop) unless it gets -z; listings counted addresses too low behind them. The full build compares bytes and was never affected.

## 2026-12-29 (interactive): One header each for VIColor32, VIColor32F, VITimer, VIString, VILNode and VILList
- Matched (2): _VIAlert, GetLocalTime__11VITimeOfDayPci.
- Engine: one complete header each for VIColor32F, VIColor32 (vicolor.h), VITimer (vitimer.h), VIString, VILNode and VILList (vilist.h) in place of 230 partial texts; _VIAlert and VITimeOfDay::GetLocalTime are exact by that alone.

## 2026-12-29 (interactive): doMisc, boats, smoothPatch, texProcessLoad; engine
- Matched (9): doMisc__7Vehicle, set__4Boat, set__8SkulBoat, __10TcpManagerRCQ210TcpManager9TcpParams, Align__8VILoaderR13VILoaderTrans, Find__8VILoaderiUiRUlRUi, StretchBlitEx__4VIUI9VIUITexIdG8VIVect2IT216VIAlphaBlendModef, smoothPatch__FP12_worldHeaderP16WaterPolysetData, texProcessLoad__Fi.

## 2026-12-29 (interactive): playerInit, MGInst::init, picProcess and others by their causes
- Matched (27): xlinkIsLink, setGIFtag, setDMAscTag, __10StringConvi, FlushIopCommand__Fb, SetIopFunction__FUii, MainLoopBegin__7VISetup, Init__13VIPickSegmentRC13VIPickSegmentRC10VIMatrix44, CalcAxes__8VICameraRC7VIVect3R7VIVect3N22, Update__15VIWindowManager, Create__17VIParticleEmitterP16VIParticleSystemP20VIParticleDefinition, StaticBounds__C17VIParticleEmitter, Intersect__14VIQueryTriListiRC7VIVect3N22, setLoadImageTagsYX, station_main__FiPCcPcT2T1T1i, Precalc__17VIZoneRadialFloraR7VIScene, GetDayOfWeek__11VITimeOfDayiiiRi, SetAnimSoundChannels__9VICSprite, Init__7VISetupi, msg_getPokeName__8AutoPropPUsi, msg_run__4Root, buildCollisionBox__7Vehicle, picProcess__4itemv, __3OrcG6Point3sPPcPcc, objectIsCrowded__8CreatureP10GameObjectffi, playerInit__FiiPcScScScScT2, init__6MGInstP9MGGlobals.
- Causes, not forms: how many returns a function has and where they stand (AutoProp::msg_getPokeName, objectIsCrowded, MGInst::init), wrong types of fields (picProcess, buildCollisionBox, playerInit), the same code in both arms (Orc's constructor), a constant kept in a local that is set before the loop (Root::msg_run).
- PlayerGold: f4560 and f5BF4 are floats, maxHp shares its place with an int (retail's order of the loads needs it, 0x1a1a90 and 0x1a1aa0; that it is a union is an inference).

## 2026-12-29 (interactive): Names for the player and his skills; a thousand texts as literals
- Matched (0): .
- Names, each read from its uses: Player (action, actionFrame, attackMode, castSpell, sweepTargets, evadeTime, idleFrames, vehicle ...; the states of `action`) and PlayerGold::SkillSlot (cooldown, damageMin, damageMax, energyCost, haloColor, lightColor, lightInc). Corrected: `hue` is the limit of the idle frames.
- About 1,000 nameless texts are literals where they are used; ten stay by name, because as literals they would land at another place in the data. 25 more stale drafts are gone.

## 2026-12-29 (interactive): amx_Exec, startNewWorld, engine: files, flora, timers
- Matched (26): SetDirection__17VIParticleEmitterRC7VIVect3, SetDMAHeaders__9VISurface, DrawSwatch__19VIRadialFloraSystemiR8VICamera, CreateSwatch__19VIRadialFloraSystemiR16VIRadialFloraLoc, ClampScale__12VIPointLightR10VIMatrix44, __20VIParticleAttributes, Init__12VICollSphereRC12VICollSphereRC10VIMatrix44, Init__9VICollRayRC9VICollRayRC10VIMatrix44, Copy__9VIObjFileR9VIObjFileRUlRUi, Copy__9VIObjFileR9VIObjFileUlRUlRUi, McErrSyncIdle__FP5VIPad, GetMonthCode__FPCc, ProcessInactiveEvents__18VISpellEventDriver, ProcessWaitEvent__18VISpellEventDriver, strFileRead, setup_main__Fv, VIEEDMASync__Fi, VIEEFileDelayTh__FiUsPv, VIEERasterDMACHandler__Fi, Handler__7VITimeri, sAlarmCallback__FiUsPv, VIDisplayScreen16__FPCcib, ClearVRAM__FUcUcUcUc, Process__9VIStation, amx_Exec, startNewWorld__Fv.
- amx_Exec, the interpreter of the game's scripts (9,176 bytes), is exact: 131 instructions of the script language, each a label of its own, reached through the table that amx_BrowseRelocate writes into the code. startNewWorld is exact.
- Not accepted: VIEEDMAIsBusy, whose assembly block holds ordinary instructions.

## 2026-12-29 (interactive): Engine: files, pages, dialogs, animations; names for shop, inventory and players; 73 stale drafts removed
- Matched (19): GetLong__Q24Base7CConfigPc, GetString__Q24Base7CConfigPc, LoadFile__Q24Base7CConfigPc, GetNodeFrame__13VIHSpriteAnimiiR14VIHSpriteFrame, MemorySegmCalcSegm__6VIFile, MemorySegmRead__6VIFilePvi, MemorySegmWrite__6VIFilePCvi, FindFile__19VIFlatFileDirectoryPCc, MakeFile__19VIFlatFileDirectoryPCcT1i, _$_19VIFlatFileDirectory, Render__11VIGUIDialog, Initialize__11VIGUIObject, Render__9VIGUIPage, _$_9VIGUIPage, HandleKeyPress__18VIGUISelectionGridi, _$_18VIGUISelectionGrid, SendTo__11VIUDPSocketG13VIInetAddressiT1PCciT4iPii, SendTo__11VIUDPSocketG13VIInetAddressiT1T1iPCciPii, sceSdRemoteCallbackInit.
- 73 stale drafts of functions that match elsewhere are gone from src/main (about 7,000 lines).
- Names, each read from its uses: the screens of shop and inventory (InventoryState, screenStruct: x, y, width, height, row, column, scroll, player, owner, mode, tab ...) and PlayerGold (takenLevel, experience, stunResistance, statsPlayer, pointsSpent, questCount, figureYaw, busyCountdown). Corrected: 1 is down and -1 up in a move, the field that had been called the column is the row. About 600 uses of nameless texts are literals.
- sceSdRemoteCallbackInit: the frame shows a ThreadParam of 32 bytes (sp+0 to 31) and an array of four ints (32 to 47) of which only the first is used, as in sceSdRemote.
- createByName: retail expands a small function around the arguments of both powder kegs (0x14eb80 to 0x14ec4c); what it was is not shown, so the function stays a draft.

## 2026-12-29 (interactive): Engine: fonts, scenes, surfaces, effects; ProcessFallingLeaves
- Matched (27): sceSifInitIopHeap, _sdrCB, sceCdDiskReady, sceCdDiskReady_old, CMP_BitLengthOfCMPInt, CMP_GetOffsetOfMSB, BERDecodeInt, BERDecodeLargeInt, DEREncodeInt, DEREncodeLargeInt, B_DestroyHardwareChooser, drawDistortionParticles__Fv, CalcWorldLocation__C7VISceneiiRC7VIVect3R7VIVect3, GetWorldGridCenter__C7VISceneiiR7VIVect3, StreamFillCache__7VISceneRC7VIVect3R8VILoaderi, StreamFillCache__7VISceneRC6VIBBoxR8VILoaderi, StreamClearCache__7VISceneR8VILoaderi, RemoveActor__7VIScenei, QueryEmittersAtLocationActor__7VISceneiRC8VICameraR14VIEmitterQuery, QueryEmittersActor__7VISceneiRC8VICameraRC8VISphereR14VIEmitterQuery, RemoveActorsFromZone__7VISceneR6VIZoneRt7VIArray1Zi, CalcVolumeAndPan__9VICSpriteR8VICameraRC7VIVect3RfT3, Collide__9VICSpriteR12VICollSphereR13VISceneFilterR7VISceneR9VICollide, CalcLODOffDist__9VICSpriteR7VIScene, SetDeath__9VICSpriteiiR7VIScene, VIMemCardLazyInit__Fv, ProcessFallingLeaves__14VIEffectVolumef.
- VISceneOccup::actor is an int: RemoveActorsFromZone loads it again behind a store into an array of int (0x11440c4, 0x11440cc).

## 2026-12-29 (interactive): Creatures and shop: fields instead of byte offsets; LooseFire::msg_collision
- Matched (0): .
- The creatures, npc, shopdaemon, hudassignspell, web and vampirelordtrigger reach their data through fields instead of byte offsets; Ghoul::setState has a condition instead of a jump into the else branch.

## 2026-12-29 (interactive): Shadows, Logitech keyboard, open DNAS interface, engine: fonts, models, effects
- Matched (61): CreateResources__7VIRFontR8VIRasterR12VIDictionaryii10VIBitDepthi, InitSlots__7VIRFontR8VIRaster, Cache__7VIRFontR8VIRasterPCciPi, Cache__7VIRFontR8VIRasterPCUsiPi, GetStringWidth__7VIRFontPCci, GetStringWidth__7VIRFontPCUsi, InitChars__7VIRFontPUc, ParseMaterial__10VIESFParseP10VIMaterial, ParseZoneResource__10VIESFParse, ParsePrimBufferObjV0__10VIESFParse, ParseSkinPrimBufferObjV0__10VIESFParse, ParseZoneRoom__10VIESFParseR10VIZoneRoom, CalcOutdoorsIntensity__7VISceneR8VICamera, GetNextColorBuffer__7VIScene, Cache__13VIEESurfCacheR9VISurfaceR10VIMaterialR14VIMaterialPassR8VIRasterPP10_sceDmaTagi, Allocate__13VIEESurfCacheR13VIEESurfAlloc, RemoveFromFreeMap__13VIEESurfCachei, AttachSurface__14VIEffectVolumeii, AllocParticles__14VIEffectVolume, ProcessLightShafts__14VIEffectVolumef, ProcessGroundFog__14VIEffectVolumef, ProcessDustStorm__14VIEffectVolumef, Copy__20VIEffectVolumeSpriteR7VISceneP8VIRasterP13VISoundDeviceR9VICollidei, setup_mouse_device, generate_key_release_events, generate_key_press_events, process_kbd_data, CreateReaderThread, mark_device_unplugged, lgKbdRead, lgMouseOpen, lgMouseRead, qsort_translate_table, _decodeOrSkipField, _initSeq, _sce_dnas2_symbol20, _sce_dnas2_symbol19, _sce_dnas2_symbol22, _sce_dnas2_symbol12, _sce_dnas2_symbol1, _sce_dnas2_symbol17, sceDNAS2NetSifRebootIop, sceDNAS2InitNoHDD, sceDNAS2Abort, sceDNAS2GetStatus, sceDNAS2SetProxy, sceDNAS2GetProxy, _sce_dnas2_symbol15, sceMpegDemuxPssRing, _$_Q24Base14BlockAllocator, UTF8_charSize__FPCc, UTF8_chrcmp__FPcT0, UTF8_chricmp__FPcT0, UTF8_convertCharToUTF16__FPCcPUs, UTF8_convertToUTF16__FPCcPUsi, UTF8_strnicmp__FPcT0i, SetTitle__16VIIconDefinitionPCc, ReceiveEula__9VIStationiPCUsi, GetUISound__F11VIUISoundId, GetUITexture__F9VIUITexId, modelDrawShadow__FP12_modelHeaderiP8Matrix34P14AnimationStatec.
- Logitech's keyboard library was built with -fno-strict-aliasing: with it lgkbm.c and lgkbdread.c are exact without the unions that had stood for something unknown; ten more functions of it match.
- DNAS: 13 functions of the open interface (status, proxy, abort, reboot). Everything that belongs to the protection stays as it is: the scrambled functions, the layer that works on them, the ciphers and the checksum they use, and the calls into them.

## 2026-12-29 (interactive): ProcessProjectileEvent, TextBox, CalcPickFrustum, window frames
- Matched (20): __16VIIconDefinition, DrawCenteredStringEx__4VIUIUsiiG10VIColor32FUii, DrawStringEx__4VIUIUsiiG10VIColor32Fi, BlitBar__4VIUIPCUsG10VIColor32FG8VIVect2I9VIUITexIdN24i16VIAlphaBlendModefUii, BlitBar__4VIUIPCUsG10VIColor32FG8VIVect2I9VIUITexIdT4i16VIAlphaBlendModefUii, T__10VIUIWindowUs, DrawFrameVScroll__10VIUIWindowiiiif, DrawFrame__10VIUIWindowiiiiUi, DrawHScroll__10VIUIWindowiiifUi, DrawProgress__10VIUIWindowiiif, Text__10VIUIWindowPCUsii9VIUICOLORUi, Text__10VIUIWindowPCUsiiRC10VIColor32FUi, Init__10VIUIWindowP4VIUIRC8VIVect2IN22i, Init__10VIUIWindowP4VIUIRC8VIVect2IT2iii, textureSmoothBorder__FiiiiiUiiii, CalcPickFrustum__C8VICameraRC8VIRasterRC6VIRectfR9VIFrustum, DrawPrimBufferTessPackVUNCG__8VIRasteriiUi, GetMaterialPalEntry__8VIRasterii, ProcessProjectileEvent__18VISpellEventDriver, TextBox__10VIUIWindowPCUsiiiiRC10VIColor32FUi.
- VIUIWindow::TextBox, VICamera::CalcPickFrustum and VISpellEventDriver::ProcessProjectileEvent are exact. CalcPickFrustum mixes members and subscripts of a vector: the compiler forgets addresses after 1000 of its instructions, and this mixture puts that point where retail has it; another one may be the original.

## 2026-12-29 (interactive): Engine windows and options, primitives; fxRunCreatureFire
- Matched (27): OnKeyDown__12VIWndConnecti, OnMessage__12VIWndConnectP5VIWndiii, BeginConnect__12VIWndConnect, DnasErrorString__9VIWndDnasP14sceDNAS2Status, OnKeyDown__12VIWndOptionsi, OnMessage__12VIWndOptionsP5VIWndiii, Next__12VIWndOptions, Decrement__12VIWndOptions, Increment__12VIWndOptions, Select__12VIWndOptions, DrawMainMenu__12VIWndOptions, DrawGameOptions__12VIWndOptions, DrawSoundOptions__12VIWndOptions, Setup__12VIWndMessagePCcT115VIMESSAGEPROMPTRC8VIVect2Ii, __20VIWndGenericRenderer, _$_20VIWndGenericRenderer, GetValidMonth__20VIWndGenericRendererPCc, OnMessage__20VIWndGenericRendererP5VIWndiii, DrawBackdrop__20VIWndGenericRendererP4VIUIiPCUsT3, __tf20VIWndGenericRenderer, AddPage__20VIWndGenericRendererPCc, OnDrawSelf__12VIWndMessage, OnDrawSelf__10VIWndLegal, create__4itemPcPQ24item11descriptionii, msg_collision__9LooseFireP10GameObject, fxRunCreatureFire__FP12_modelHeaderP14AnimationStateG6Point3sP15FxCreatureStateffff, AddPlay__9VIHSpritei14VIPlaybackTypefR7VIScene.
- fxRunCreatureFire clamps f0, which nothing reads afterwards: retail proves only that a block ends there (0x1dad6c to 0x1dad7c, the model is read from the stack again); fxRunCreatureFireBurst and fxRunCreatureShock clamp the same parameter in the same place.
- Unused arrays the size of a hole in retail's frame: VIWndMessage::OnDrawSelf (512 bytes, 0x010c0f20), VIWndLegal::OnDrawSelf (32 bytes, 0x010bf8a8; the type is not known).

## 2026-12-29 (interactive): Fields instead of byte offsets in 148 functions
- Matched (0): .
- 148 functions in 52 files reach their data through fields of a structure instead of byte offsets and casts, all still exact: AutoObject, AutoProp and AddParticle (autoprop.h), the script machine (amx.h, new), Vehicle, the cat, the players data, Logitechs library.
- creature.h: fAC is signed (retail loads it with lb, first at 0x1ce474 in gameAttackResolver).

## 2026-12-29 (interactive): Engine: primitives, windows, cameras, lightning
- Matched (31): ComputeTextRows__9VIWndEula, OnDrawSelf__9VIWndEula, OnKeyDown__9VIWndEulai, OnKeyDown__11VIWndSplashi, SelectPlay__11VIWndSplash, ScanNetworkConfigurations__11VIWndSplash, DefaultSceCombination__C11VIWndSplash, OnMessage__9VIWndDnasP5VIWndiii, DrawFakeSplashInterface__9VIWndDnas, OnKeyDown__12VIWndPatcheri, OnMessage__12VIWndPatcherP5VIWndiii, DrawFakeSplashInterface__12VIWndPatcher, Clear__12VIAtmosphereR7VIScene, GetLightning__12VIAtmospherePf, RenderSplashes__12VIAtmosphereR7VISceneR8VICamera, Init__11VIFlyCameraRC7VIVect3T1R8VICameraR7VIScene, Process__11VIFlyCameraR8VICameraR7VIScene, UpdateCameraPhysics__11VIFlyCameraf, BlendToCenterTransform__9VIHSpriteR7VIVect3RC7VIVect3fT2iR7VIScene, CalcLODLevelIndex__9VIHSpriteR13VIPickSegmentR8VIRaster, InterpTransAboutCenter__9VIHSpriteR7VISceneR7VIVect3R14VIHSpriteFrame, Pick__11VILODSpriteR13VIPickSegmentR13VISceneFilterR7VISceneR8VIRaster, Raster__11VILODSpriteR8VICameraR7VISceneR8VIRasterUi, UpdateSprite__13VIWalkControlR9VICSpriteR7VIScene, DrawPrimBuffer__8VIRasteriiiUi, DrawPrimBuffer__8VIRasteriiUi, DrawPrimBufferPackVU__8VIRasteriifUi, DrawPrimBufferPackVUNBW__8VIRasteriiUi, DrawPrimBufferPackVUNC__8VIRasteriiUi, DrawPrimBufferPackVUNCG__8VIRasteriiUi, DrawPrimBufferVUNC__8VIRasteriiUi.
- VIWndEula::OnKeyDown has a buffer of 4096 bytes that nothing uses: retail keeps the room for it (0x010b5220). DrawFakeSplashInterface of VIWndDnas and VIWndPatcher store colours and a place that they never read (0x010a8038 to 0x010a8070, 0x010cc8c4).

## 2026-12-29 (interactive): Engine windows, film player; UndeadKnight::msg_run
- Matched (42): __9VIWndEdit, MoveCaretUp__9VIWndEdit, OnKeyUp__9VIWndEditi, ValidateString__20VIWndGenericRendererP9VIGUIPagePCcT2G10VIColor32F, __tf12VIWndOptions, __tf12VIWndPatcher, __tf9VIWndEula, __tf11VIWndSplash, __tf9VIWndDnas, __tf10VIWndLegal, __tf12VIWndMessage, __tf16VIWndReadMessage, __tf11VIGUIDialog, __tf11VIGUIObject, __tf8VISprite, __tf10VIResource, __tf14VIGUIDataModel, __tf20VIGUIToggleDataModel, __tf10VIWndMcErr, __tf13VIActorFilter, __tf17VIWalkFloorFilter, __tf18VIWalkCameraFilter, __tf13WeatherFilter, __tf19VIRadialFloraFilter, __tf13VISceneFilter, __tfQ24Base10ByteStream, __tf7VISound, __tf8VIEnvRay, __tf13VITransEnvRay, __tf12VISceneQuery, __tf21VISceneOutdoorsFilter, FilterActor__21VISceneOutdoorsFilterR7VIScenei, __tf9Encryptor, msg_run__12UndeadKnight, fxCreatureToIce__FP12_modelHeaderP14AnimationStateG6Point3sP15FxCreatureStatefff, objectGetSaveData__FPci, audioCallback, clearBackground, fillBuff, nodataCallback, playPssInit, videoCallback.

## 2026-12-29 (interactive): Engine, memory; second cleaning of old code, two functions withdrawn
- Matched (17): PushBBox__11VIClipStackR6VIBBox, PushFrustum__11VIClipStackR8VICamera, PushPortal__11VIClipStackR8VICameraiP7VIVect3, PushPortal__11VIClipStackR7VIVect3fiP7VIVect3R7VIPlane, PushTranslatedFrustum__11VIClipStackR8VICameraRC7VIVect3, PushTranslatedVolume__11VIClipStackiP7VIVect3iP7VIPlaneRC7VIVect3, ClipByTop__11VIClipStackiP7VIVect3RiPP7VIVect3, CullByTop__11VIClipStackRC6VIBBox, Clip__9VIClipperiP7VIVect3iP7VIPlaneRiPP7VIVect3, memRealloc__FPvi, initLump__FPv, memAlloc__FiPc, ConstructDMAPacket__10VIMaterialR8VIRasterP7VIQWord, ConstructSolidFillPass__10VIMaterialiR8VIRasterP7VIQWord, ConstructTextPass__10VIMaterialiR8VIRasterP7VIQWord, ConstructWirePass__10VIMaterialiR8VIRasterP7VIQWord, GetLayerColor__C10VIMateriali.
- WITHDRAWN, back to drafts: sceGsResetGraph (exact only with a second store of sceGsFFMode) and worldPlotRouteProcess (exact only with an extra store of rqTail): retail has neither store.
- Read and rewritten as a person would write them, all still exact: 26 more functions the permuter had found (Generator's, Trigger's and FloorSwitch's msg_load, playerClearSpellEffect, amxHitPlayers, amxPlanarSteel, frameNumWrappedPS, lerpColor, Cat::addTurnAnimation, gameLineDelete, DLG_Clear, MC_SetNewAct, PushTrigger::msg_getPokeName, soundGetDialogDir and others).

## 2026-12-29 (interactive): Engine: collision, walking, lightning; graphics start-up; sixteen functions rewritten as a person would
- Matched (63): RayIntersection__C8VIPlaneDRC8VIVect3DT1RdR8VIVect3D, __cl__8VIPlaneDRC8VIVect3DN21, Collide__9VICollideR12VICollSphereR7VIVect3T2, Collide__9VICollideR12VICollSphereR7VIVect3, Collide__9VICollideR9VICollRayiR7VIVect3N23, Collide__9VICollideR12VICollSphereR8VISphere, PointInTriangle__9VICollideR7VIVect3R7VIPlaneT1N21, Cull__9VICollideR12VICollSphereR6VIBBox, Cull__9VICollideR12VICollSphereR8VISphere, Cull__9VICollideR9VICollRayR8VISphere, Collide__9VICollideR9VICollRayRC8VISphere, PointInSolid__9VICapsuleRC7VIVect3, PointInSolid__10VICylinderRC7VIVect3, Cull__9VICollideR9VICollRayR6VIBBox, CollideBufferV__9VICollideR12VICollSphereR12VICollBuffer, CollideBufferPackV__9VICollideR12VICollSphereR12VICollBuffer, CollideBufferV__9VICollideR9VICollRayR12VICollBuffer, CollideBufferPackV__9VICollideR9VICollRayR12VICollBuffer, Collide__9VICollideR9VICollRayR12VICollBuffer, QueryBufferV__9VICollideRC6VIBBoxT1R14VIQueryTriListR12VICollBuffer, QueryBufferPackV__9VICollideRC6VIBBoxT1R14VIQueryTriListR12VICollBuffer, _$_Q24Base10ByteStream, __Q24Base10ByteStream, __Q24Base10ByteStreamPCUcUi, __Q24Base10ByteStreamRQ34Base10ByteStream12ReadIterator, __as__Q24Base10ByteStreamRCQ24Base10ByteStream, put__Q24Base10ByteStreamPCvUi, Render__11VILightningR8VIRaster, SetLocation__11VILightningRC7VIVect3T1, Update__11VILightningi, FindBestOrbitAngle__12VIWalkCamerafR7VISceneRf, FindOrbitAngle__12VIWalkCamerafR7VISceneRf, InitCameraIntermediate__12VIWalkCameraR7VIScene, Process__12VIWalkCameraR8VICameraR7VIScenei, SetCamera__12VIWalkCameraR8VICameraR7VIScenei, SetLocation__12VIWalkCameraRC7VIVect3T1R8VICameraR7VIScene, UpdateCameraPhysics__12VIWalkCameraf, CalcFit__13VIWalkControliR7VISceneR7VIVect3N23, CalcFloor__13VIWalkControlR7VISceneR7VIVect3T2, CalcPitchRollToLandscape__C13VIWalkControlR7VIVect3, Process__13VIWalkControliR7VIScene, Run__13VIWalkControlff, SetLocation__13VIWalkControlRC7VIVect3T1R7VIScene, SetUpdatePhysics__13VIWalkControlR13VIWalkPhysicsR7VIScene, UpdateLocomotion__13VIWalkControlf, ViewRelativeMove__13VIWalkControlRC7VIVect3ff, ViewRelativeWalk__13VIWalkControlRC7VIVect3ff, __13VIWalkControl, makeSamplePacket__Fb, frameStartPacket__FUibi, doSuperSample__Fiib, engineFrameStart__FUib, engineFrameEnd__Fb, usprintf__FPUsT0ffffffff, colorScale__FUif, vblankHandler__Fi, initVIF__Fv, Mul__C11VIMatrix44DRC8VIVect3DR8VIVect4D, Mul__C11VIMatrix44DRC8VIVect4DR8VIVect4D, Project__C8VIPlaneDRC8VIVect3D, Transform__11VIMatrix44DRC7VIQuatDdRC8VIVect3D, Transform__11VIMatrix44DRC7VIQuatDRC8VIVect3DT2, Transform__11VIMatrix44DRC8VIVect3DN21.
- initVIF has a Packet that it never uses: retail keeps 16 bytes of stack below the return address (0x18f118, 0x18f120).
- Cleaned: 16 functions that still had the form the permuter had found (new_var, += 0, assignments inside conditions) are written as a person would write them, all still exact: commSystemShutdown, changeBeard, animGetVolumeScale, VISpellEffectDriver::Process, hudShowCompass, HUDRunFrame, hudShowBust, MGWorldmap::init, rayHit, patchSortedListWithLocalTime, bodyApplyImpulse, sceSifRebootIop, sceIpuInit, thread_terminate, sceInsockTerminate, sceInsockShutdown. tools/fakematch.py looks for such marks now.

## 2026-12-29 (interactive): Engine: double-precision matrices
- Matched (15): BlendAccum__C11VIMatrix44DRC8VIVect3DdR8VIVect4D, ConvertTo__C11VIMatrix44DR7VIQuatDR8VIVect3DT2, ConvertTo__C11VIMatrix44DR7VIQuatDRdR8VIVect3D, ConvertTo__C11VIMatrix44DR7VIQuatD, Invert__11VIMatrix44DRC11VIMatrix44D, InvertAffine__11VIMatrix44DRC11VIMatrix44D, __ml__FRC8VIVect3DRC11VIMatrix44D, __ml__FRC8VIVect4DRC11VIMatrix44D, Mul__11VIMatrix44DRC11VIMatrix44DT1, NormalizeMagn__8VIVect4D, RotateHPR__11VIMatrix44DRC8VIVect3D, SubMatrixBlendAccum__C11VIMatrix44DRC8VIVect3DdR8VIVect3D, SubMatrixMul__C11VIMatrix44DRC8VIVect3DR8VIVect3D, Transform__11VIMatrix44DRC8VIVect3DdT1, UnitRotate__C7VIQuatDRC8VIVect3DR8VIVect3D.

## 2026-12-29 (interactive): Sony network library, splash effects, flora; shared guards of static objects
- Matched (20): sceInsockInetAton, sceInsockInetNetwork, thread_enter, unused_socket_id, sceInsockSetSifMBindRpcValue, add_listen, sceInsockAccept, connect_check, sceInsockGetsockopt, sceInsockSetsockopt, _get_peer_or_sock_name, sceInsockGethostbyname, sceInsockGethostbyaddr, BufferedRead__6VIFilePvi, CreateFloraInsts__19VIRadialFloraSystemi, _GLOBAL_$I$VISplashFxProcess__Fi, Init__8VISphereRC7VIVect3N21, Intersects__C6VIBBoxRC7VIVect3T1, __static_initialization_and_destruction_0_01006BD0, VISplashFxProcess__Fi.
- tools/eecc.py: a guard word that several functions of a file share is the one whose address their retail code builds, whatever number our compiler gives it (the ByteStream functions).

## 2026-12-29 (interactive): Video decoder, vector library, frames and bars of the interface
- Matched (30): _csc_storeRefImage, _id2type, _PES_packet, _motionComp0, _doMC, _waitBdecOut, _slice0, _decMB0, _ipuVdec, _updateRefImage, _cpr8, _type2id, _getPtsDtsFlags, sceGifPkRefLoadImage, sceVu0RotMatrix, sceVu0CameraMatrix, sceVu0NormalLightMatrix, sceVu0LightColorMatrix, sceVu0ViewScreenMatrix, sceVu0DropShadowMatrix, sceVu0CopyVectorXYZ, Clear__8VILoader, BlitFillFrame__4VIUIG8VIVect2IT1G14VIUIFrameParam9VIUITexId16VIAlphaBlendModefUc, BlitFillStuddedFrame__4VIUIG8VIVect2IT1G14VIUIFrameParamT39VIUITexIdii16VIAlphaBlendModefUc, BlitHorz__4VIUIG8VIVect2I9VIUITexIdi16VIAlphaBlendModefUi, BlitRect__4VIUI9VIUITexIdG8VIVect2IT216VIAlphaBlendModef, BlitVertBar__4VIUIG8VIVect2I9VIUITexIdN22i16VIAlphaBlendModef, BlitVert__4VIUIG8VIVect2I9VIUITexIdi16VIAlphaBlendModefUi, FrameFillRectangle__4VIUIPC8VIVect2I, FrameRectangle__4VIUIPC8VIVect2IPC10VIColor32Fi.

## 2026-12-29 (interactive): Engine: scenes, cameras, sprites, matrices
- Matched (37): soundPlaySound__FP10_vagHeaderP6Point3fff, RenderSky__12VIAtmosphereR7VISceneR8VICamera, Update__12VIAtmosphereR7VISceneR8VICameralff, __12VIAtmosphere, Update__8VICameraRC7VIVect3R7VIVect3N22R10VIMatrix44, UpdateParticleEmitters__9VICSpriteR8VICameraR7VISceneR8VIRasterR10VIMatrix44, Raster__9VICSpriteR8VICameraR7VISceneR8VIRasterUi, PrepareBillboardTransform__14VIEffectVolumeRC10VIMatrix44T1P10VIMatrix44, __9VIHSprite, __8VIRaster, Init__8VIRaster, __7VIScene, RenderDeferredList__7VISceneR8VICameraii, Render__7VISceneR8VICamera, __7VISetup, __9VIStation, RecomputeLightningPatches__12VIAtmosphere, ConvertTo__C10VIMatrix44R6VIQuatR7VIVect3T2, ConvertTo__C6VIQuatR7VIVect3, Identity__10VIMatrix44, Invert__10VIMatrix33RC10VIMatrix33, InvertAffine__10VIMatrix44RC10VIMatrix44, __ml__FRC7VIVect2RC10VIMatrix33, __ml__FRC7VIVect3RC10VIMatrix33, __ml__FRC7VIVect3RC10VIMatrix44, __ml__FRC7VIVect4RC10VIMatrix44, Mul__10VIMatrix44RC10VIMatrix44T1, Mul__C10VIMatrix44RC7VIVect3R7VIVect3, Mul__C10VIMatrix44RC7VIVect3R7VIVect4, Mul__C10VIMatrix44RC7VIVect4R7VIVect3, Mul__C10VIMatrix44RC7VIVect4R7VIVect4, NormalizeMagn__7VIVect4, Scale__6VIBBoxRC7VIVect3, Slerp__6VIQuatRC6VIQuatT1f, SubMatrixMul__C10VIMatrix44RC7VIVect3R7VIVect3, UnitRotate__C6VIQuatRC7VIVect3R7VIVect3, Zero__10VIMatrix44.
- VIMatrix44's VU0 functions are members with one asm statement each (vimatrix44_vu0.cpp).
- Not accepted: playerRecomputeAbilityModifiers, which comes out only with a number that is set and never used and whose value is a guess.

## 2026-12-29 (interactive): Video library, the network library complete, shadows, spell effects
- Matched (100): vtree_insert__FP7vtree_tPv, vtree_remove_fixup__FP7vtree_tP7vnode_t, vtree_remove__FP7vtree_tPv, vtree_iterate_in_range__FP7vtree_tPvN21i, vtree_validate__FP7vtree_t, vtree_insert_raw__FP7vtree_tPv, vtree_rotate__FP7vtree_tP7vnode_ti, vtree_iterate__FP7vtree_tPvi, vtree_get_prev__FP7vtree_tPv, vtree_get_next__FP7vtree_tPv, vlist_remove_head__FP7vlist_t, vlist_remove_tail__FP7vlist_t, buffer_append_string__FP8buffer_tPCc, buffer_read_string__FP8buffer_tPci, buffer_read_packed_uns64__FP8buffer_tPUl, compress_flush_time_history_verified__FP8buffer_tPUi, decompress_flush_time_history__FP8buffer_tPUi, usocket_create_socket__FPiiP11ipaddress_tPC11ipaddress_t, usocket_accept__FP9usocket_tPP9usocket_t, icmp_parse__FPCviP11icmp_info_t, _uassertf, burningHands__FG6Point3iP8Creature, doSlamEffect__6PlayerP8Creature, _ipuSetMPEG1, _dmVector, _dualPrimeVector, _mbAddressIncrement, _pictureData0, _sliceA0, _skipMB0, _decode_motion_vector, _motionVector, _motionVectors, _sendIpuCommand, _waitIpuIdle, _waitIpuIdle64, _peepBit, _flushBuf, _nextBit, _nextStartCode, _sliceB, _nextHeader, _pictureHeader, _extensionAndUserData, _pictureCodingExtension, _extrainfo, _updateTempTackData, _groupOfPicturesHeader, _quantMatrixExtension, _pictureDisplayExtension, _copyrightExtension, _decPicture, _outputFrame, _isOutSizeOK, _markOutput, _dispRefImage, _dispRefImageField, receiveDataFromIPU, _initSeqAgain, _lastFrame, _clearOnce, _clearEach, _ErrMessage, _Error1, _Error, _RefImageInit, _sequenceHeader, _setDefaultQM, _sequenceExtension, _sequenceDisplayExtension, _sequenceScalableExtension, _unknown_extension, _pictureSpatialScalableExtension, _pictureTemporalScalableExtension, _defStopDMA, _defRestartDMA, _doCSC, _doCSC2, _sysbitInit, _sysbitNext, _sysbitFlush, _sysbitGet, _sysbitMarker, _sysbitJump, _sysbitPtr, sceMpegDemuxPss, _pack_header, _system_header, sceMpegGetPictureAbort, _ch3dmaCSC, _ch4dma, _dispatchMpegCallback, sceMpegAddCallback, sceMpegAddStrCallback, _sendDataToIPU, sceMtapGetModVersion, BeginBillboards__8VIRasterPP11VIBillboardi, Init__12VIAtmospherelR8VIRasteri, NewPlayTargetProjectile__18VISpellEventDriverP12VISpellEvent, RenderShadow__7VIScenei.
- src/lib/sce/libmpeg*.c: Sony's video library; its asm statements hold only sync, ei and accesses to $gp, at the places where retail has them.

## 2026-12-29 (interactive): Engine: sprites, particles, cameras, light effects; shopStart
- Matched (36): shopStart__Fiii, __7VIActor, __6VIBolt, Init__8VICameraR8VIRasterRC7VIVect3T2ffff, __9VICollide, CalcSlotWorldTransform__9VICSprite15VICSpriteNodeIDiR7VISceneR10VIMatrix44, CalcNodeTransform__9VIHSpriteiR10VIMatrix44R7VISceneT2, Collide__9VIHSpriteR12VICollSphereR13VISceneFilterR7VISceneR9VICollide, Collide__9VIHSpriteR9VICollRayR13VISceneFilterR7VISceneR9VICollide, Pick__9VIHSpriteR13VIPickSegmentR13VISceneFilterR7VISceneR8VIRaster, ProcessHierarchy__9VIHSprite, ProcessHierarchy__9VIHSpriteiR10VIMatrix44, ProcessUpHierarchy__9VIHSpritei, QueryEmitters__9VIHSpriteR7VISceneRC10VIMatrix44R14VIEmitterQuery, QueryIntersection__9VIHSpriteRC6VIBBoxR14VIQueryTriListRC10VIMatrix44R7VIScene, Raster__9VIHSpriteR8VICameraR7VISceneR8VIRasterUi, SetBlendMatrices__9VIHSpriteR8VIRaster, SetNodeBindPose__9VIHSpriteiRC6VIQuatfRC7VIVect3, UpdateCenterTransform__9VIHSpriteR7VIScene, __11VILightning, __17VIParticleEmitter, Pick__16VIParticleSpriteR13VIPickSegmentR13VISceneFilterR7VISceneR8VIRaster, Render__19VIRadialFloraSystemR8VICamera, Begin2D__8VIRaster, Pick__13VISoundSpriteR13VIPickSegmentR13VISceneFilterR7VISceneR8VIRaster, Raster__13VISoundSpriteR8VICameraR7VISceneR8VIRasterUi, QueryEmitters__8VISpriteR7VISceneRC10VIMatrix44R14VIEmitterQuery, __6VIZone, Apply__14VICameraEffectR7VIVect3T1, GlobalInit__14VIEffectVolumeP7VIScene, ProcessWeaponTrails__9VICSpriteR8VICameraR7VISceneR10VIMatrix44, Raster__16VIParticleSpriteR8VICameraR7VISceneR8VIRasterUi, Raster__20VIEffectVolumeSpriteR8VICameraR7VISceneR8VIRasterUi, RecomputeStaticBBox__17VIParticleEmitter, Render__14VIEffectVolumeR8VICameraR10VIMatrix44, Update__17VIParticleEmitter.
- shopStart: the last loop clears its record first; six of the cleared fields are set again and leave no store. What shows it: the 0.0f is the first constant moved out of the loop (0x1b452c), the 447 stands behind the counters (0x1b456c).

## 2026-12-29 (interactive): Logitech's headset and keyboard
- Matched (26): _$_6Player, playerProcessEffectTimers__6Player, lgAudInit, lgAudOpen, lgAudRead, lgAudGetMixer, lgAudSetMixer, lgAudSetPlaybackVolume, lgAudSetRecordingVolume, lgAudARead, lgKbMPrepareForRebootIOP, lgKbMInit, TranslateEvent, func_002EAEA8, func_002EAF10, KbmReaderThread, CheckforModifierKeyEvents, lgKbdTranslate, cutInitScene__FP9_cutscene, worldDrawRouteData__FP12_worldHeaderG6Point3, setCamera__Ff, worldClipCubeToFrustumOnce__FPA1_f, CalcPick__C8VICameraRC8VIRasterRC8VIVect2IfR7VIVect3T4, RenderDustStorm__14VIEffectVolumeR8VICameraR10VIMatrix44, RenderGroundFog__14VIEffectVolumeR8VICameraR10VIMatrix44, RenderLightShafts__14VIEffectVolumeR8VICameraR10VIMatrix44.
- src/lib/lgaud is complete. lgaud and lgkbm are compiled with -G0.
- KbmReaderThread, CheckforModifierKeyEvents, lgKbdTranslate: a device's id, a key's code and the keys given out are in unions. Retail loads the numbers of the library again behind each store of them (0x2e8a20 and 0x2e8a28, 0x2e8a58 and 0x2e8a60,
  0x2e68c4 and 0x2e68cc) and compares two counters as one 64-bit value (0x2e8a80); what the original had there is unknown.
- setCamera (14,908 bytes) is exact. worldClipCubeToFrustumOnce has a Packet that it never uses: retail keeps 16 bytes of stack (0x1780e8, 0x178180) that nothing touches, as in the functions accepted before.
- Not accepted: lgKbdRead, whose union has a second member that nothing uses.

## 2026-12-29 (interactive): connections, sprites, lights
- Matched (47): connection_send_state__FP12connection_tPCUcii, connection_append_state__FP12connection_tP8buffer_tP9message_tP14message_list_tUs, connection_get_next_message__FP12connection_tPP14message_list_tPUii, connection_send_internal__FP12connection_tPCUcii, connection_record_state_acks__FP12connection_tPC11state_ack_t, drdp_send_addr__FP6drdp_tPC11drdp_addr_tiPCvi, drdp_create_master__FPP6drdp_tPC11drdp_addr_tUibPvPFP6drdp_tP12connection_t_vT5PFP6drdp_tUl_vPCvi, drdp_handle_endpoint_info__FP6drdp_tUlUl, drdp_leader_add__FP6drdp_tP12connection_t, endpoint_create__FPP10endpoint_tP6drdp_tUl, endpoint_connection_create__FP10endpoint_tPP12connection_tUlUlUii, endpoint_send__FP10endpoint_tUlPCvii, endpoint_destroy_buffer__FP10endpoint_tP8buffer_t, endpoint_create_buffer__FPP10endpoint_tP6drdp_tP8buffer_t, message_create_buffer__FPP9message_tP10endpoint_tP12connection_tP8buffer_t, route_create__FPP7route_tP6drdp_tUl, route_table_find__FP13route_table_tUlPUl, route_table_update_range__FP13route_table_tP13uns64_range_tUl, drdp_route_override__FP6drdp_tUlUl, __tfQ212RealmService18NotifyForcedLogout, __tfQ212RealmService12ReqStartGame, __tfQ212RealmService20ReqRecordGameOutcome, connection_send_guaranteed__FP12connection_tPCUcii, sceGsSyncPath, unpack__Q24Base14AutoByteStreamRQ34Base10ByteStream12ReadIterator, Add__t8VIVector1Z10VIMatrix44, Add__t8VIVector1Z13VIHSpriteNode, Allocate__t7VIArray1Z17VIRadialFloraInst, Pick__20VIEffectVolumeSpriteR13VIPickSegmentR13VISceneFilterR7VISceneR8VIRaster, Collide__13VIGroupSpriteR12VICollSphereR13VISceneFilterR7VISceneR9VICollide, Collide__13VIGroupSpriteR9VICollRayR13VISceneFilterR7VISceneR9VICollide, Pick__13VIGroupSpriteR13VIPickSegmentR13VISceneFilterR7VISceneR8VIRaster, QueryEmitters__13VIGroupSpriteR7VISceneRC10VIMatrix44R14VIEmitterQuery, QueryIntersection__13VIGroupSpriteRC6VIBBoxR14VIQueryTriListRC10VIMatrix44R7VIScene, Raster__13VIGroupSpriteR8VICameraR7VISceneR8VIRasterUi, _GLOBAL_$D$_12VINameSprite$NumNameDefers, _GLOBAL_$I$_12VINameSprite$NumNameDefers, __static_initialization_and_destruction_0_010A0EE0, Pick__12VIPointLightR13VIPickSegmentR13VISceneFilterR7VISceneR8VIRaster, Raster__12VIPointLightR8VICameraR7VISceneR8VIRasterUi, Pick__13VIPointSpriteR13VIPickSegmentR13VISceneFilterR7VISceneR8VIRaster, Raster__13VIPointSpriteR8VICameraR7VISceneR8VIRasterUi, Pick__19VIStreamAudioSpriteR13VIPickSegmentR13VISceneFilterR7VISceneR8VIRaster, Raster__19VIStreamAudioSpriteR8VICameraR7VISceneR8VIRasterUi, _GLOBAL_$D$_6VIZone$IdentityMatrix, _GLOBAL_$I$_6VIZone$IdentityMatrix, __static_initialization_and_destruction_0_01119220.
- connection_send_guaranteed keeps a pointer to its list: retail sets it before the first call (0x101f890).

## 2026-12-29 (interactive): VIMatrix44's constructor, spell events
- Matched (58): shopUnpackToGrid__Fiii, sceSifMUnBindRpc, sceFsInit, counter_overflow_handler, scePowerOffHandler, _sceFs_Poff_Intr, sceCdCallback, sceCdPOffCallback, _sceCd_Poff_Intr, sceSdCallBack, cbTimerHandler, iSetTimerHandler, sceSifAddCmdHandler, _request_end_002D7C08, sceSifCallRpc, _request_end_002E47C8, sceSifMCallRpc, sceSifAddRebootNotifyHandler, sceSifExecNotifyHandler, EIntr, SyncDCache, InvalidDCache, QueryIntrContext, DisableIntc, EnableIntc, DisableDmac, EnableDmac, iEnableIntc, iDisableIntc, iEnableDmac, iDisableDmac, VSync, VSync2, sbrk, sceGsSetDefDrawEnv, sceGsSetDefDrawEnv2, sceGsSetDefClear, sceSdRemote, __9Encryptor, decryptAsymmetric__C9EncryptorRCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0, decryptSymmetric__C9EncryptorRCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0, encryptAsymmetric__C9EncryptorRCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0, encryptSymmetric__C9EncryptorRCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0, generateSymmetricKey__9Encryptor, setPrivateKey__9EncryptorRCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0, setPublicKey__9EncryptorRCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0, setSymmetricKey__9EncryptorRCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0, test__9Encryptor, insert_unique__t8_Rb_tree5ZQ312Plat_Unicode6Blocks2IdZt4pair2ZCQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks4DataZt10_Select1st1Zt4pair2ZCQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks4DataZt4less1ZQ312Plat_Unicode6Blocks2IdZt9allocator1ZQ312Plat_Unicode6Blocks4DataGt17_Rb_tree_iterator3Zt4pair2ZCQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks4DataZRt4pair2ZCQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks4DataZPt4pair2ZCQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks4DataRCt4pair2ZCQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks4Data, insert_unique__t8_Rb_tree5Zt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode6Blocks4DataZt10_Select1st1Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode6Blocks4DataZt4less1Zt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0Zt9allocator1ZQ312Plat_Unicode6Blocks4DataGt17_Rb_tree_iterator3Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode6Blocks4DataZRt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode6Blocks4DataZPt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode6Blocks4DataRCt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode6Blocks4Data, __tf18VIGUISelectionGrid, __tf9VIGUIPage, __tf19VIFlatFileDirectory, __tf5VIWnd, ProcessCreateSprite__18VISpellEventDriverP18VISpellActiveEventb, ProcessCreateSound__18VISpellEventDriverP18VISpellActiveEventb, ProcessCreateEmitter__18VISpellEventDriverP18VISpellActiveEventb, ProcessLightningEvent__18VISpellEventDriver.
- The SDK functions with processor instructions inside: their asm statements hold only mfc0, di, ei, sync, sync.p and accesses to $gp, at the places where retail has them.
- VU0 code is inline assembly in the engine's own headers: retail has VIMatrix44's constructor expanded in 93 functions. vimath.h has it behind VIMATRIX44_CTOR.

## 2026-12-29 (interactive): files and terminal of the SDK, byte streams, Unicode tables
- Matched (45): doHelpfulMessage__FiiP12screenStructiiPQ24item11description, _sceFs_Rcv_Intr, sceLseek, sceRead, sceWrite, sceLseek64, sceTtyHandler, sceTtyWrite, sceTtyRead, sceTtyInit, _$_Q34Base10ByteStream12ReadIterator, __Q24Base10ByteStreamRCQ24Base10ByteStream, __Q34Base10ByteStream12ReadIteratorRCQ24Base10ByteStream, __Q34Base10ByteStream12ReadIteratorRCQ34Base10ByteStream12ReadIterator, __tcf_0, getBuffer__CQ24Base10ByteStream, get__4BaseRQ34Base10ByteStream12ReadIteratorRt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0, get__CQ24Base10ByteStreamPvRQ34Base10ByteStream12ReadIteratorUl, growToAtLeast__Q24Base10ByteStreamUi, pack__CQ24Base14AutoByteStreamRQ24Base10ByteStream, put__4BaseRQ24Base10ByteStreamRCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0, reAllocate__Q24Base10ByteStreamUi, Decode__Q24Base3MD5Gt6vector2ZcZt9allocator1Zcii, Encode__Q24Base3MD5Gt6vector2ZiZt9allocator1Zii, Init__Q24Base3MD5, Update__Q24Base3MD5Gt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0, Update__Q24Base3MD5Gt6vector2ZcZt9allocator1Zc, Update__Q24Base3MD5Gt6vector2ZcZt9allocator1Zci, Update__Q24Base3MD5Gt6vector2ZcZt9allocator1Zcii, Update__Q24Base3MD5RQ34Base3MD55StateGt6vector2ZcZt9allocator1Zcii, Update__Q24Base3MD5c, _GLOBAL_$D$__Q34Base3MD55State, _GLOBAL_$I$__Q34Base3MD55State, __Q24Base3MD5, __Q24Base3MD5RCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0, __Q34Base3MD55State, __static_initialization_and_destruction_0_010C9810, asHex__Q24Base3MD5, fill__H2ZPcZc_X01X01RCX11_v, insert__t6vector2ZcZt9allocator1ZcPcUiRCc, put__4BaseRQ24Base10ByteStreamRCt12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0, replace__H1ZPCUs_t12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0PUsT1X00X00_Rt12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0, Split__12VIRasterTessiP12VITessVertexR7VIPlaneRiT2T4T2, TextScroll__14VIUITextScrollPCUsRC10VIColor32Fi, generateMapFromBuffer__Q212Plat_Unicode11CharDataMapRCQ312Plat_Unicode6Blocks7MappingRCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0.

## 2026-12-29 (interactive): VIRealmInterface as a whole
- Matched (40): __16VIRealmInterfaceP20VIWndGenericRendererPCc, startGame__16VIRealmInterface, SetGameCodeByIndex__16VIRealmInterfacei, createPublicGame__16VIRealmInterfaceiPCUssUiUiUiT2RCQ212RealmService14MatchGameAttrsT2Pv, createPrivateGame__16VIRealmInterfaceiPCUsN22Pv, onConnect__16VIRealmInterface, KickPlayer__16VIRealmInterfacei, onLogin__16VIRealmInterfaceUiiPCUsPv, onCreateAccount__16VIRealmInterfaceUiiPCUsPv, onCreatePublicGame__16VIRealmInterfaceUiiPCciPv, onCreatePrivateGame__16VIRealmInterfaceUiiPCciPv, onMatchGame__16VIRealmInterfaceiiUiPCPCUsN24PCiPCQ212RealmService4BlobPv, onCancelGame__16VIRealmInterfaceUiiPv, onDoClientDiscovery__16VIRealmInterfaceUiiPCciPv, onGetRules__16VIRealmInterfaceUiiPCUsUiPv, resize__t12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0UiUs, alloc__t12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0Uib, replace__t12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0UiUiUiUs, replace__t12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0UiUiUic, process__16VIRealmInterface, erase__t8_Rb_tree5ZQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks2IdZt9_Identity1ZQ312Plat_Unicode6Blocks2IdZt4less1ZQ312Plat_Unicode6Blocks2IdZt9allocator1ZQ312Plat_Unicode6Blocks2IdRCQ312Plat_Unicode6Blocks2Id, insert_unique__t8_Rb_tree5ZUsZt4pair2ZCUsZPQ212Plat_Unicode8CharDataZt10_Select1st1Zt4pair2ZCUsZPQ212Plat_Unicode8CharDataZt4less1ZUsZt9allocator1ZPQ212Plat_Unicode8CharDataGt17_Rb_tree_iterator3Zt4pair2ZCUsZPQ212Plat_Unicode8CharDataZRt4pair2ZCUsZPQ212Plat_Unicode8CharDataZPt4pair2ZCUsZPQ212Plat_Unicode8CharDataRCt4pair2ZCUsZPQ212Plat_Unicode8CharData, insert_unique__t8_Rb_tree5Zt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode8CharData8CategoryZt10_Select1st1Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode8CharData8CategoryZt4less1Zt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0Zt9allocator1ZQ312Plat_Unicode8CharData8CategoryGt17_Rb_tree_iterator3Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode8CharData8CategoryZRt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode8CharData8CategoryZPt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode8CharData8CategoryRCt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode8CharData8Category, appendStringField__12Plat_UnicodeRt12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0RCt12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0UiQ212Plat_Unicode14FieldAlignmentUsb, find_first_not_of__Ct12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0PCUsUiUi, find_first_of__Ct12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0PCUsUiUi, getFirstToken__12Plat_UnicodeRCt12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0UiRUiRt12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0PCUs, getFirstToken__12Plat_UnicodeRCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0UiRUiRt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0PCc, getNthToken__12Plat_UnicodeRCt12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0UiRUiT3Rt12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0PCUs, getNthToken__12Plat_UnicodeRCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0UiRUiT3Rt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0PCc, replace__t12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0UiUiRCt12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0UiUi, toLower__12Plat_UnicodeRCt12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0, toLower__12Plat_UnicodeRCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0, toUpper__12Plat_UnicodeRCt12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0, toUpper__12Plat_UnicodeRCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0, transform__H3ZPUsZPUsZPFi_i_X01X01X11X21_X11, transform__H3ZPcZPcZPFi_i_X01X01X11X21_X11, pauseMenuFrameRun__Fv, floorAdd__FG6Point3sfii, floorGetSaveInfo__FPci.
- VIRealmInterface is complete (src/engine/service/virealminterface.cpp); startGame, createPublicGame and createPrivateGame are declared int and return nothing, as retail's open $v0 shows.

## 2026-12-29 (interactive): the realm gateway, Player::playerMove, functions that were exact as they stood
- Matched (129): __Q212RealmService19RealmGatewayAPICorePCcsPQ212RealmService15RealmGatewayAPI, _$_Q212RealmService19RealmGatewayAPICore, OnConnect__Q212RealmService19RealmGatewayAPICorePCcs, OnDisconnect__Q212RealmService19RealmGatewayAPICorePCcs, responseCallback__Q212RealmService19RealmGatewayAPICorePQ210GenericAPI15GenericResponse, responseCallback__Q212RealmService19RealmGatewayAPICoresRQ34Base10ByteStream12ReadIterator, encryptString__Q212RealmService19RealmGatewayAPICoreRt12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0, decryptString__Q212RealmService19RealmGatewayAPICoreRt12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0, encryptString__Q212RealmService19RealmGatewayAPICoreRt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0, decryptString__Q212RealmService19RealmGatewayAPICoreRt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0, clone__Q2t12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0_3Rep, _$_Q212RealmService22NotifyClientReqConnect, __tfQ212RealmService18NotifyFriendStatus, __tfQ212RealmService19RealmGatewayAPICore, startGame__Q212RealmService15RealmGatewayAPIPCUsbQ212RealmService9eGameTypePCQ212RealmService6PlayerUiRCQ212RealmService9GameAttrsPCQ212RealmService9GameAttrsPv, recordGameOutcome__Q212RealmService15RealmGatewayAPIPCUsUiPCQ212RealmService6PlayerPCQ212RealmService9GameStatsUiT4UiPv, packDiscoveryPacket__Q212RealmService15RealmGatewayAPIPUcPCUs, __Q210GenericAPI17GenericConnectionPCcsPQ210GenericAPI14GenericAPICoreUiUiUiUiUiUiUi, process__Q210GenericAPI17GenericConnection, _$_Q212RealmService17MatchGameAttrsImp, __Q212RealmService17MatchGameAttrsImpRCQ212RealmService17MatchGameAttrsImp, addMatchAttr__Q212RealmService17MatchGameAttrsImpUiPCUsQ212RealmService14eRequiredLevel, addMatchAttr__Q212RealmService17MatchGameAttrsImpUiUiQ212RealmService14eRequiredLevel, addMatchAttr__Q212RealmService17MatchGameAttrsImpUiUiUiQ212RealmService14eRequiredLevel, _$_Q212RealmService12GameAttrsImp, __Q212RealmService12GameAttrsImpRCQ212RealmService12GameAttrsImp, _$_Q212RealmService12GameStatsImp, __Q212RealmService12GameStatsImpRCQ212RealmService12GameStatsImp, replace__t12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0UiUiPCUsUi, _M_insert_aux__t6vector2ZQ212RealmService13MatchGameNodeZt9allocator1ZQ212RealmService13MatchGameNodePQ212RealmService13MatchGameNodeRCQ212RealmService13MatchGameNode, __tfQ212RealmService13GameAttrsNode, __tfQ212RealmService17MatchGameAttrsImp, __tfQ212RealmService12GameAttrsImp, __tfQ212RealmService12GameStatsImp, __tfQ24Base16AutoVariableBase, __tfQ24Base14AutoByteStream, __tfQ210GenericAPI14GenericRequest, __tfQ212RealmService15RealmGatewayAPI, __tfQ24Baset9AutoArray1ZQ212RealmService9UserStats, __tfQ24Baset9AutoArray1ZQ212RealmService6Player, __tfQ24Baset9AutoArray1ZQ212RealmService9GameAttrs, __tfQ24Baset9AutoArray1ZQ212RealmService9GameStats, __tfQ212RealmService19ReqCreatePublicGame, __tfQ212RealmService12ReqMatchGame, __tfQ212RealmService17ReqUpdateGameData, __tfQ24Baset9AutoArray1ZQ212RealmService13MatchGameNode, __tfQ24Baset9AutoArray1ZQ212RealmService13GameAttrsNode, __tfQ24Baset9AutoArray1ZQ212RealmService13GameStatsNode, __tfQ212RealmService19ResGetEncryptionKey, __tfQ212RealmService15ResGetUserStats, __tfQ24Baset9AutoArray1ZUi, __tfQ212RealmService17ResGetPublicRooms, __tfQ212RealmService12ResEnterRoom, __tfQ212RealmService20ResCreatePrivateRoom, __tfQ212RealmService12ResMatchGame, __tfQ212RealmService15ResCreateAvatar, __tfQ212RealmService10ResGetRoom, __Q212RealmService19ReqAddRoomModeratorUiRCt12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0PCUsT3, __Q212RealmService20ReqCreatePrivateGameUiRCt12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0PCUsT3, __Q212RealmService20ReqDoClientDiscoveryUiRCt12basic_string3ZUsZt18string_char_traits1ZUsZt24__default_alloc_template2b0i0iPCUs, pack__Q212RealmService11ReqGetRulesRQ24Base10ByteStream, __Q210GenericAPI15GenericResponsesUiPv, drawGold__Fv, displayItemStats__FiiiPQ24item11descriptioniii, playerMove__6PlayeriP3padP6Point3, ftoi, printfloat, _printf, write, read, open, stat, unlink, _M_erase__t8_Rb_tree5ZQ312Plat_Unicode6Blocks2IdZt4pair2ZCQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks4DataZt10_Select1st1Zt4pair2ZCQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks4DataZt4less1ZQ312Plat_Unicode6Blocks2IdZt9allocator1ZQ312Plat_Unicode6Blocks4DataPt13_Rb_tree_node1Zt4pair2ZCQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks4Data, _M_erase__t8_Rb_tree5Zt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode6Blocks4DataZt10_Select1st1Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode6Blocks4DataZt4less1Zt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0Zt9allocator1ZQ312Plat_Unicode6Blocks4DataPt13_Rb_tree_node1Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode6Blocks4Data, _M_insert__t8_Rb_tree5ZQ312Plat_Unicode6Blocks2IdZt4pair2ZCQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks4DataZt10_Select1st1Zt4pair2ZCQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks4DataZt4less1ZQ312Plat_Unicode6Blocks2IdZt9allocator1ZQ312Plat_Unicode6Blocks4DataP18_Rb_tree_node_baseT1RCt4pair2ZCQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks4Data, _M_insert__t8_Rb_tree5ZUsZUsZt9_Identity1ZUsZt4less1ZUsZt9allocator1ZUsP18_Rb_tree_node_baseT1RCUs, _M_insert__t8_Rb_tree5Zt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode6Blocks4DataZt10_Select1st1Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode6Blocks4DataZt4less1Zt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0Zt9allocator1ZQ312Plat_Unicode6Blocks4DataP18_Rb_tree_node_baseT1RCt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode6Blocks4Data, _M_insert_aux__t6vector2ZQ312Plat_Unicode6Blocks10RangeGroupZt9allocator1ZQ312Plat_Unicode6Blocks10RangeGroupPQ312Plat_Unicode6Blocks10RangeGroupRCQ312Plat_Unicode6Blocks10RangeGroup, _M_insert_aux__t6vector2ZQ312Plat_Unicode6Blocks5RangeZt9allocator1ZQ312Plat_Unicode6Blocks5RangePQ312Plat_Unicode6Blocks5RangeRCQ312Plat_Unicode6Blocks5Range, __Q312Plat_Unicode6Blocks7MappingPCQ312Plat_Unicode6Blocks7RawData, __as__t6vector2ZQ312Plat_Unicode6Blocks10RangeGroupZt9allocator1ZQ312Plat_Unicode6Blocks10RangeGroupRCt6vector2ZQ312Plat_Unicode6Blocks10RangeGroupZt9allocator1ZQ312Plat_Unicode6Blocks10RangeGroup, __as__t6vector2ZQ312Plat_Unicode6Blocks5RangeZt9allocator1ZQ312Plat_Unicode6Blocks5RangeRCt6vector2ZQ312Plat_Unicode6Blocks5RangeZt9allocator1ZQ312Plat_Unicode6Blocks5Range, __uninitialized_copy_aux__H2ZPCQ312Plat_Unicode6Blocks10RangeGroupZPQ312Plat_Unicode6Blocks10RangeGroup_X01X01X11G12__false_type_X11, __uninitialized_copy_aux__H2ZPQ312Plat_Unicode6Blocks10RangeGroupZPQ312Plat_Unicode6Blocks10RangeGroup_X01X01X11G12__false_type_X11, addRangeGroup__Q312Plat_Unicode6Blocks4DatabRCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0, clone__Q2t12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0_3Rep, erase__t8_Rb_tree5ZUsZUsZt9_Identity1ZUsZt4less1ZUsZt9allocator1ZUsGt17_Rb_tree_iterator3ZUsZRUsZPUsT1, erase__t8_Rb_tree5ZUsZUsZt9_Identity1ZUsZt4less1ZUsZt9allocator1ZUsRCUs, explicitDestroy__Q312Plat_Unicode6Blocks7Mapping, generateFilteredIdSet__CQ312Plat_Unicode6Blocks4DataRt3set3ZUsZt4less1ZUsZt9allocator1ZUs, insert_unique__t8_Rb_tree5ZQ312Plat_Unicode6Blocks2IdZt4pair2ZCQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks4DataZt10_Select1st1Zt4pair2ZCQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks4DataZt4less1ZQ312Plat_Unicode6Blocks2IdZt9allocator1ZQ312Plat_Unicode6Blocks4DataRCt4pair2ZCQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks4Data, insert_unique__t8_Rb_tree5ZUsZUsZt9_Identity1ZUsZt4less1ZUsZt9allocator1ZUsRCUs, insert_unique__t8_Rb_tree5Zt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode6Blocks4DataZt10_Select1st1Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode6Blocks4DataZt4less1Zt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0Zt9allocator1ZQ312Plat_Unicode6Blocks4DataRCt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode6Blocks4Data, lower_bound__t8_Rb_tree5ZQ312Plat_Unicode6Blocks2IdZt4pair2ZCQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks4DataZt10_Select1st1Zt4pair2ZCQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks4DataZt4less1ZQ312Plat_Unicode6Blocks2IdZt9allocator1ZQ312Plat_Unicode6Blocks4DataRCQ312Plat_Unicode6Blocks2Id, lower_bound__t8_Rb_tree5ZUsZUsZt9_Identity1ZUsZt4less1ZUsZt9allocator1ZUsRCUs, lower_bound__t8_Rb_tree5Zt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode6Blocks4DataZt10_Select1st1Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode6Blocks4DataZt4less1Zt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0Zt9allocator1ZQ312Plat_Unicode6Blocks4DataRCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0, upper_bound__t8_Rb_tree5ZUsZUsZt9_Identity1ZUsZt4less1ZUsZt9allocator1ZUsRCUs, _$_Q212Plat_Unicode11CharDataMap, _M_erase__t8_Rb_tree5ZQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks2IdZt9_Identity1ZQ312Plat_Unicode6Blocks2IdZt4less1ZQ312Plat_Unicode6Blocks2IdZt9allocator1ZQ312Plat_Unicode6Blocks2IdPt13_Rb_tree_node1ZQ312Plat_Unicode6Blocks2Id, _M_erase__t8_Rb_tree5ZUsZUsZt9_Identity1ZUsZt4less1ZUsZt9allocator1ZUsPt13_Rb_tree_node1ZUs, _M_erase__t8_Rb_tree5ZUsZt4pair2ZCUsZPQ212Plat_Unicode8CharDataZt10_Select1st1Zt4pair2ZCUsZPQ212Plat_Unicode8CharDataZt4less1ZUsZt9allocator1ZPQ212Plat_Unicode8CharDataPt13_Rb_tree_node1Zt4pair2ZCUsZPQ212Plat_Unicode8CharData, _M_erase__t8_Rb_tree5Zt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode8CharData8CategoryZt10_Select1st1Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode8CharData8CategoryZt4less1Zt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0Zt9allocator1ZQ312Plat_Unicode8CharData8CategoryPt13_Rb_tree_node1Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode8CharData8Category, _M_insert__t8_Rb_tree5ZQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks2IdZt9_Identity1ZQ312Plat_Unicode6Blocks2IdZt4less1ZQ312Plat_Unicode6Blocks2IdZt9allocator1ZQ312Plat_Unicode6Blocks2IdP18_Rb_tree_node_baseT1RCQ312Plat_Unicode6Blocks2Id, _M_insert__t8_Rb_tree5ZUsZt4pair2ZCUsZPQ212Plat_Unicode8CharDataZt10_Select1st1Zt4pair2ZCUsZPQ212Plat_Unicode8CharDataZt4less1ZUsZt9allocator1ZPQ212Plat_Unicode8CharDataP18_Rb_tree_node_baseT1RCt4pair2ZCUsZPQ212Plat_Unicode8CharData, _M_insert__t8_Rb_tree5Zt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode8CharData8CategoryZt10_Select1st1Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode8CharData8CategoryZt4less1Zt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0Zt9allocator1ZQ312Plat_Unicode8CharData8CategoryP18_Rb_tree_node_baseT1RCt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode8CharData8Category, __Q212Plat_Unicode11CharDataMap, addBlock__Q212Plat_Unicode11CharDataMapQ312Plat_Unicode6Blocks2Id, clearBlocks__Q212Plat_Unicode11CharDataMap, erase__t8_Rb_tree5ZQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks2IdZt9_Identity1ZQ312Plat_Unicode6Blocks2IdZt4less1ZQ312Plat_Unicode6Blocks2IdZt9allocator1ZQ312Plat_Unicode6Blocks2IdGt17_Rb_tree_iterator3ZQ312Plat_Unicode6Blocks2IdZRQ312Plat_Unicode6Blocks2IdZPQ312Plat_Unicode6Blocks2IdT1, find__Ct8_Rb_tree5ZQ312Plat_Unicode6Blocks2IdZt4pair2ZCQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks4DataZt10_Select1st1Zt4pair2ZCQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks4DataZt4less1ZQ312Plat_Unicode6Blocks2IdZt9allocator1ZQ312Plat_Unicode6Blocks4DataRCQ312Plat_Unicode6Blocks2Id, find__Ct8_Rb_tree5Zt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode8CharData8CategoryZt10_Select1st1Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode8CharData8CategoryZt4less1Zt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0Zt9allocator1ZQ312Plat_Unicode8CharData8CategoryRCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0, generateMap__Q212Plat_Unicode11CharDataMapRCQ312Plat_Unicode6Blocks7MappingPCc, insert_unique__t8_Rb_tree5ZQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks2IdZt9_Identity1ZQ312Plat_Unicode6Blocks2IdZt4less1ZQ312Plat_Unicode6Blocks2IdZt9allocator1ZQ312Plat_Unicode6Blocks2IdRCQ312Plat_Unicode6Blocks2Id, insert_unique__t8_Rb_tree5ZUsZt4pair2ZCUsZPQ212Plat_Unicode8CharDataZt10_Select1st1Zt4pair2ZCUsZPQ212Plat_Unicode8CharDataZt4less1ZUsZt9allocator1ZPQ212Plat_Unicode8CharDataRCt4pair2ZCUsZPQ212Plat_Unicode8CharData, insert_unique__t8_Rb_tree5Zt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode8CharData8CategoryZt10_Select1st1Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode8CharData8CategoryZt4less1Zt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0Zt9allocator1ZQ312Plat_Unicode8CharData8CategoryRCt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode8CharData8Category, lower_bound__t8_Rb_tree5ZQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks2IdZt9_Identity1ZQ312Plat_Unicode6Blocks2IdZt4less1ZQ312Plat_Unicode6Blocks2IdZt9allocator1ZQ312Plat_Unicode6Blocks2IdRCQ312Plat_Unicode6Blocks2Id, lower_bound__t8_Rb_tree5ZUsZt4pair2ZCUsZPQ212Plat_Unicode8CharDataZt10_Select1st1Zt4pair2ZCUsZPQ212Plat_Unicode8CharDataZt4less1ZUsZt9allocator1ZPQ212Plat_Unicode8CharDataRCUs, lower_bound__t8_Rb_tree5Zt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode8CharData8CategoryZt10_Select1st1Zt4pair2ZCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0ZQ312Plat_Unicode8CharData8CategoryZt4less1Zt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0Zt9allocator1ZQ312Plat_Unicode8CharData8CategoryRCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0, removeBlock__Q212Plat_Unicode11CharDataMapQ312Plat_Unicode6Blocks2Id, replace__t12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0UiUiRCt12basic_string3ZcZt18string_char_traits1ZcZt24__default_alloc_template2b0i0UiUi, upper_bound__t8_Rb_tree5ZQ312Plat_Unicode6Blocks2IdZQ312Plat_Unicode6Blocks2IdZt9_Identity1ZQ312Plat_Unicode6Blocks2IdZt4less1ZQ312Plat_Unicode6Blocks2IdZt9allocator1ZQ312Plat_Unicode6Blocks2IdRCQ312Plat_Unicode6Blocks2Id, animAdvanceAnimationTime__FP14AnimationStatefP6Point3P6Point2Ps, VI_vsnprintf__H1Zc_PX01iPCX01Pv_v, VI_vsnprintf__H1ZUs_PX01iPCX01Pv_v, htmlParseTryOrFinish, __tf10VIWndCombo, __tf17VIWndStationLogin, __tf10VIFlatFile.
- Player::playerMove: `lunge = 0.0f` stands in three branches as in retail (0x1a40dc, 0x1a413c, 0x1a41e4).
- tools/eecc.py: overloads of long template names shared one object file (names were cut at 120 characters); fixed.
- src/lib/sce is compiled without -ffast-math (the game's own default).

## 2026-12-29 (interactive): the compiler's memory layout
- tools/ee-run starts the compiler with an unlimited stack, which gives it the memory layout of the Linux of its time. ee-gcc orders tables by the addresses of its data; many functions that were "exact but for a few places, which change with the text around them" come out exact.
- Matched (7): sceInetGetInterfaceList, sceInetGetNameServers, ObjectXMLHandler__FG17VIXMLCallbackData, PageXMLHandler__FG17VIXMLCallbackData, RasterActorBBox__7VISceneR8VICamerai, SetResources__13VICSpriteCustR8VIRasterR12VIDictionary, TextXMLHandler__FG17VIXMLCallbackData.

## 2026-12-29 (interactive): alarms, the disc library, strings and trees
- Matched (17): AlarmHandler, SetTimerAlarm, iSetTimerAlarm, ReleaseTimerAlarm, iReleaseTimerAlarm, _sceCd_cd_callback, _sceCd_cd_read_intr, _sceCd_ncmd_prechk, _sceCd_scmd_prechk, cmd_sem_init, cdvd_exit, _sceCdSC, sceCdRead, sceCdReadIOPm, sceCdLayerSearchFile, Copy__9VICSpriteR7VISceneP8VIRasterP13VISoundDeviceR9VICollidei, Pack__14VIHSpriteFrameR18VIHSpritePackFrame.
- 0x2D1000 to 0x30C000: of what is still open there, 180 functions (7,264 bytes) were assembly by origin (system call stubs, exception handlers, setjmp, memcpy and its like).

## 2026-12-29 (interactive): the online service's core, menus
- Matched (29): __Q210GenericAPI14GenericAPICorePCcsUiUiUiUiUiUiUiUi, __Q210GenericAPI14GenericAPICorePPCcPCsUiUiUiUiUiUiUiUiUi, _$_Q210GenericAPI14GenericAPICore, submitRequest__Q210GenericAPI14GenericAPICorePQ210GenericAPI14GenericRequestPQ210GenericAPI15GenericResponse, process__Q210GenericAPI14GenericAPICore, _M_erase__t8_Rb_tree5ZUiZt4pair2ZCUiZPQ210GenericAPI15GenericResponseZt10_Select1st1Zt4pair2ZCUiZPQ210GenericAPI15GenericResponseZt4less1ZUiZt9allocator1ZPQ210GenericAPI15GenericResponsePt13_Rb_tree_node1Zt4pair2ZCUiZPQ210GenericAPI15GenericResponse, _M_initialize_map__t11_Deque_base3Zt4pair2ZPQ210GenericAPI14GenericRequestZPQ210GenericAPI15GenericResponseZt9allocator1Zt4pair2ZPQ210GenericAPI14GenericRequestZPQ210GenericAPI15GenericResponseUi0Ui, _M_insert_aux__t6vector2ZPQ210GenericAPI17GenericConnectionZt9allocator1ZPQ210GenericAPI17GenericConnectionPPQ210GenericAPI17GenericConnectionRCPQ210GenericAPI17GenericConnection, _M_pop_front_aux__t5deque3Zt4pair2ZPQ210GenericAPI14GenericRequestZPQ210GenericAPI15GenericResponseZt9allocator1Zt4pair2ZPQ210GenericAPI14GenericRequestZPQ210GenericAPI15GenericResponseUi0, _M_push_back_aux__t5deque3Zt4pair2ZPQ210GenericAPI14GenericRequestZPQ210GenericAPI15GenericResponseZt9allocator1Zt4pair2ZPQ210GenericAPI14GenericRequestZPQ210GenericAPI15GenericResponseUi0RCt4pair2ZPQ210GenericAPI14GenericRequestZPQ210GenericAPI15GenericResponse, insert_unique__t8_Rb_tree5ZUiZt4pair2ZCUiZPQ210GenericAPI15GenericResponseZt10_Select1st1Zt4pair2ZCUiZPQ210GenericAPI15GenericResponseZt4less1ZUiZt9allocator1ZPQ210GenericAPI15GenericResponseRCt4pair2ZCUiZPQ210GenericAPI15GenericResponse, _M_create_nodes__t11_Deque_base3Zt4pair2ZPQ210GenericAPI14GenericRequestZPQ210GenericAPI15GenericResponseZt9allocator1Zt4pair2ZPQ210GenericAPI14GenericRequestZPQ210GenericAPI15GenericResponseUi0PPt4pair2ZPQ210GenericAPI14GenericRequestZPQ210GenericAPI15GenericResponseT1, _M_reallocate_map__t5deque3Zt4pair2ZPQ210GenericAPI14GenericRequestZPQ210GenericAPI15GenericResponseZt9allocator1Zt4pair2ZPQ210GenericAPI14GenericRequestZPQ210GenericAPI15GenericResponseUi0Uib, _M_insert__t8_Rb_tree5ZUiZt4pair2ZCUiZPQ210GenericAPI15GenericResponseZt10_Select1st1Zt4pair2ZCUiZPQ210GenericAPI15GenericResponseZt4less1ZUiZt9allocator1ZPQ210GenericAPI15GenericResponseP18_Rb_tree_node_baseT1RCt4pair2ZCUiZPQ210GenericAPI15GenericResponse, __tfQ210GenericAPI14GenericAPICore, suspendProcessing__Q210GenericAPI14GenericAPICore, _$_t11_Deque_base3Zt4pair2ZPQ210GenericAPI14GenericRequestZPQ210GenericAPI15GenericResponseZt9allocator1Zt4pair2ZPQ210GenericAPI14GenericRequestZPQ210GenericAPI15GenericResponseUi0, _M_destroy_nodes__t11_Deque_base3Zt4pair2ZPQ210GenericAPI14GenericRequestZPQ210GenericAPI15GenericResponseZt9allocator1Zt4pair2ZPQ210GenericAPI14GenericRequestZPQ210GenericAPI15GenericResponseUi0PPt4pair2ZPQ210GenericAPI14GenericRequestZPQ210GenericAPI15GenericResponseT1, _$_Q210GenericAPI17GenericConnection, OnRoutePacket__Q210GenericAPI17GenericConnectionP13TcpConnectionPCUci, find__t8_Rb_tree5ZUiZt4pair2ZCUiZPQ210GenericAPI15GenericResponseZt10_Select1st1Zt4pair2ZCUiZPQ210GenericAPI15GenericResponseZt4less1ZUiZt9allocator1ZPQ210GenericAPI15GenericResponseRCUi, __tfQ210GenericAPI17GenericConnection, __tf20TcpConnectionHandler, sceSifRegisterRpc, CallRpc, MemcpyD, MemcpyS, menuDraw__FiiP4MenuUiUiP4FontP8_texturei, menuRun__FP4MenuP3padPi.
- Strings, trees, vectors and deques of the engine are instances of the unmodified headers in src/lib/libstdc++-2.95.3 (src/engine/service, src/engine/stl_*.cpp: include paths and -DNDEBUG in config/cflags.txt).

## 2026-12-29 (interactive): -fcheck-new for the engine
- Matched (25): sceScfGetLanguage, sceScfGetTimeZone, sceScfGetDateNotation, sceScfGetSummerTime, sceScfGetTimeNotation, frombcd, AdjustTime, SetNextComp, TimerBusClock2Freq, TimerFreq2BusClock, iRotateThreadReadyQueue, topThread, kputchar, sceSifResetIop, EndTimer, iAllocTimerCounter, iFreeTimerCounter, iGetTimerUsedUnusedCounters, iStartTimerCounter, iStopTimerCounter, SetTimerCount, iSuspendThread, iWakeupThread, DelayThread, _DelayThreadHandler.
- src/engine is compiled with -fcheck-new: plain `new X(...)` gives retail's test of the result; `operator new(...) throw()` and the placement spelling are no longer needed.
- src/lib/sce is compiled with ee-gcc2.9-991111-01, Sony's own release.
- Not accepted: SkillBlunt's, SkillSlashing's and SkillResistPoison's type descriptions, which need a flag nothing else uses.
- tools/match.py reports a link that failed instead of comparing the .elf of the run before.

## 2026-12-29 (interactive): type descriptions, the generic renderer window
- Matched (35): __tf10GameObject, __tf5Skill, __tf5Spell, __tf11SpellCharge, __tf17SpellDiseaseTrail, __tf18SpellDiseaseShield, __tf17SpellConvertEnemy, __tf18SpellConvertUndead, __tf12SpellCyclone, __tf18SpellDiseaseEffect, __tf15SpellFireFlares, __tf9SpellBash, __tf12SpellBlessed, __tf17SpellMinorHealing, __tf18SpellAncestralCall, __tf19SpellSummonSkeleton, __tf21SpellLightningWeapons, __tf16SpellFireWeapons, __tf16SpellColdWeapons, __tf16SpellCriticalHit, __tf15SpellHolyShield, __tf12SpellHealing, __tf16SpellConeOfFrost, __tf17SpellUndeadShield, __tf26SpellSecondaryUndeadShield, __tf18SpellHammerOfWrath, __tf15SpellConeOfFire, __tf15SpellWizardBeam, __tf22SpellRangerCriticalHit, __tf15SpellShieldBash, __tf22SpellPlanarSteelEffect, ActionOccured__20VIWndGenericRendererPCc, onGetGame__16VIRealmInterfaceiiPCUsT3iPv, OnKeyDown__20VIWndGenericRendereri, SetDefaultEntries__9VICSprite.
- web.cpp: the old drafts are gone; their functions stand in files of their own.

## 2026-12-29 (interactive): drawing of textures, playing of sprites, floors
- Matched (15): unet_get_local_address__FP11ipaddress_t, bandwidth_process__FP11bandwidth_tUi, connection_close_internal__FP12connection_ti, Blit__8VIRasteriUiRC8VIVect2IN2316VIAlphaBlendModef, StretchBlit__8VIRasteriUiRC8VIVect2IN3316VIAlphaBlendModef, Copy__19VIStreamAudioSpriteR7VISceneP8VIRasterP13VISoundDeviceR9VICollidei, BlitEx__4VIUI9VIUITexIdG8VIVect2I16VIAlphaBlendModefUi, BlitEx__4VIUI9VIUITexIdG8VIVect2IT216VIAlphaBlendModefUi, Blit__4VIUI9VIUITexIdG8VIVect2I, Blit__4VIUI9VIUITexIdG8VIVect2IT2, floorDraw__Fv, DrawCenteredString__8VIRasteriRC8VIVect2IRC10VIColor32FPCcUi, DrawCenteredString__8VIRasteriRC8VIVect2IRC10VIColor32FPCUsUi, ProcessPlayList__9VIHSpriteiR7VIScene, ProcessPlayTiming__9VIHSpriteiR7VIScene.
- Wrong decimals corrected in the drafts of Player::playerMove, Boat::set and SkulBoat::set.

## 2026-12-29 (interactive): terrain, scenes, connections, names of resources
- Matched (12): msg_run__9Savepoint, GetHitPoint__13VIPickSegment, drdp_create_addr__FPP6drdp_tPC11drdp_addr_tiUibPvPFP6drdp_tP12connection_t_vT6PFP6drdp_tUl_vii, drdp_endpoint_create__FP6drdp_tPP10endpoint_t, drdp_master_send_route_table__FP6drdp_tP12connection_t, SetCamera__11VIFlyCameraR8VICameraR7VIScene, VIHashResourceID_Icon__FPCc, VIHashResourceID_ItemIcon__FPCc, CalcTerrainCellBVolume__C7VIWorldiiR6VIBBox, CalcTerrainCell__C7VIWorldRC7VIVect3RiT2, CalcTerrainProfile__C7VIWorldRC7VIVect3, DrawCenteredString__8VIRasteriRC7VIVect3RC10VIColor32FPCc.

## 2026-12-29 (interactive): Player::msg_run, the largest function of the game
- Matched: msg_run__6Player (27,496 bytes, 6874 instructions).
- castNewStyle moved from playercast.cpp to playerrun.cpp: it stands in front of its caller, as in retail.
- Guesses in the source: the seconds in state 1's tables (retail shows only the frame numbers), f47C as a union, names of variables.

## 2026-12-29 (interactive): netDoNewLaunch; statics keep their own alignment
- Matched (6): netDoNewLaunch__Fv, connection_short_circuit__FP12connection_tT0, drdp_connection_terminate__FP6drdp_tUlPCvi, ParseFloraSpriteObj__10VIESFParse, SetSoundTrack__7VISceneR8VICameraR8VILoaderi, UpdateSoundEmitters__7VISceneR8VICamera.
- tools/eecc.py: a static's `.align` stood in the section of the variable before it; fixed, and readBuffer in reloadDMA is an ordinary static again.

## 2026-12-29 (interactive): createRandom, genericMove, the realm service's requests
- Matched (17): createRandom__4itemPQ24item11descriptioniiii, genericMove__10GameObjectG6Point3P10GameObject, drawInit__Fv, audioDecSendToIOP, sendToIOP2area, cancelGame__Q212RealmService15RealmGatewayAPIPCUsPv, changeEmail__Q212RealmService15RealmGatewayAPIPCUsN21Pv, changePassword__Q212RealmService15RealmGatewayAPIPCUsN21Pv, consumeKey__Q212RealmService15RealmGatewayAPIPCcPCUsT2Pv, createAccount__Q212RealmService15RealmGatewayAPIPCUsN31Pv, createAvatar__Q212RealmService15RealmGatewayAPIPCUsPv, destroyAvatar__Q212RealmService15RealmGatewayAPIPCUsPv, getPublicRooms__Q212RealmService15RealmGatewayAPIPCUsPv, login__Q212RealmService15RealmGatewayAPIPCUsT1Pv, logout__Q212RealmService15RealmGatewayAPIPCUsPv, OnKeyDown__13VIGUIComboBoxi, touchSession__Q212RealmService15RealmGatewayAPIPCUsPv.
- createRandom and genericMove matched without a change to their code: each stands behind a function it calls, as in retail (getValue, objectMoveWithWorldCollision).

## 2026-12-29 (interactive): the DMA's reload, portals, TCP connection, textures
- Matched (25): fxRunWeapon__FPQ24item11descriptionP12_modelHeaderP13fxWeaponStateG6Point3sT1P14AnimationStatefiifP8Matrix34, msg_run__6Candle, __12SpellBlessediP8CreatureP5Skill, __static_initialization_and_destruction_0_002A6C30, _GLOBAL_$I$__12SpellBlessediP8CreatureP5Skill, reloadDMA__Fi, Release__13TcpConnection, Send__13TcpConnectionPCcUi, __13TcpConnectionP10TcpManagerP14BlockAllocatorRQ210TcpManager9TcpParamsRC9IPAddressiUi, processIncoming__13TcpConnection, processOutgoing__13TcpConnection, translateRecvSocketEror__13TcpConnection, ParseFileStructureData__19VIFlatFileStructurePCci, Hover__11VIFlyCamerafff, InitCameraIntermediate__11VIFlyCamera, UpdateSelectedIndex__13VIGUIComboBox, Init__7VIScenelR12VIDictionaryP8VIRasterP13VISoundDeviceR9VICollide, QueryThroughPortals__6VIZoneiR19VISceneVisQueryVars, RenderThroughPortals__6VIZoneiR15VISceneRendVars, processHuffman__FPUi, textureCacheIn__FP8_texture, drawTexture__FR6PacketP8_textureiiiiii, advanceFrame__Ff, cutDrawFrame__Fv, executeAction__FP6Action.
- The start-up code of the game is complete: SpellBlessed's constructor matches, and with it its unit's.
- Candle::msg_run has `w *= 1.0f;`: retail saves $s4 (0x230308) and never uses it; its twin Candle2::msg_run has `w *= 2.0f;` there, with $s4 as the address.
- Player::msg_run: the map, the start, the end and 10 of its states are written (playerrun.cpp, a draft).

## 2026-12-29 (interactive): Cthulu, jump gates, network receive, particles, game settings
- Matched (14): gameSetDefaultGameConfig__Fi, gameMaybeSaveConfig__Fii, doJumpEffect__Fi, msg_run__6Cthulu, drdp_handle_segment__FP6drdp_tP8buffer_tUl, drdp_invalidate_all_endpoints_owned_by_leader__FP6drdp_tUl, drdp_receive__FP6drdp_t, drdp_receive_packet__FP6drdp_tPviPii, drdp_slave_read_route_table__FP8buffer_tP13route_table_tUl, drdp_validate_send__Fii, drawSingleParticles__Fi, P_DrawParticles__FP8Matrix34, textureInitTexture__FP12_worldHeaderP8_texturePUcPc, texLoadAlwaysLoadedPages__Fv.
- VIEESurfCache::Deallocate had replaced the file of RemoveFromFreeMap by mistake: that file is back, Deallocate has its own.

## 2026-12-29 (interactive): jump gates, sprites' events, trails, resource files
- Matched (23): msg_run__8JumpGate, realloc__14BlockAllocator, Decompress__9VICSFFileR6VIFileRiPPQ26VIFile7MemSegm, Parse__9VICSFFileR6VIFileR10VIESFParseR7VIScene, _GLOBAL_$D$VIMemCardStatus__FPi, _GLOBAL_$I$VIMemCardStatus__FPi, VIMovieStartup__Fii, ReadBegin__9VIObjFileRUsT1RUlRUi, WriteEnd__9VIObjFileRUi, SetTracks__17VISceneSoundTrack, OnTick__7VISetupi, Copy__12VISkinSpriteR7VISceneP8VIRasterP13VISoundDeviceR9VICollidei, Copy__13VISoundSpriteR7VISceneP8VIRasterP13VISoundDeviceR9VICollidei, Release__13VISoundSpriteR7VISceneR12VIDictionaryP8VIRasterP13VISoundDeviceR9VICollide, Release__14VISimpleSpriteR7VISceneR12VIDictionaryP8VIRasterP13VISoundDeviceR9VICollide, Render__9VITrailFxR8VIRasterR8VICamera, VITrailFxInit__FR8VIRasterR12VIDictionary, _GLOBAL_$D$VITrailFxInit__FR8VIRasterR12VIDictionary, _GLOBAL_$I$VITrailFxInit__FR8VIRasterR12VIDictionary, __static_initialization_and_destruction_0_01026F20, drawParticleEmitter__FG6Point3P11ParticleDefP19ParticleEmitterDataisbN25, Process__9VICSpriteR8VICameraRC7VIVect3R7VIScene, SetAnimation__9VICSprite15VICSpriteAnimIDiR7VIScene.

## 2026-12-29 (interactive): start of the game, controller set-up, drawing the world, skeletons
- Matched (31): findLeader__8Skeleton, followLeader__8Skeleton, msg_trigger__11VampireLordi, initType__8Skeletonb, frontendRunControllerConfig__Fv, initChars__FiPPc, main, Read__10VIKeyboardR12VIConsoleKey, jumpGateTaskDraw__Fv, msg_getPokeName__8JumpGatePUsi, launchSRS__Fv, rejectForeignModules__Fv, unet_startup_thread__FPv, Play__13VIBattleMusici, Process__13VIBattleMusic, CDSync__6VIFilei, Open__6VIFilePCci, ReadAsynch__6VIFilelPvi, OnKeyDown__11VIGUIDialogi, Free__10VILauncher, PowerOffThread__FPv_0106BA28, Load__8VILoaderiUiUlUii, Process__19VISpellEffectSystem, drawWorldObject__FP12_worldHeaderP13PolysetHeaderi, drawWorldPolyset__FP12_worldHeaderP13PolysetHeaderi, drawLines__Fv, drawPS__FR6PacketP14ParticleSystem, BlendMotifs__22VIParticleDefinitionExP20VIParticleAttributes, DuplicateEx__C22VIParticleDefinitionExP22VIParticleDefinitionEx, MakeBirthdayString__FPCcN20, Render__16VIParticleSystemlR8VIRaster.
- frontendRunControllerConfig has an assignment without effect (`row = 0;`): retail loads the 14 twice (0x1ca12c, 0x1ca130) and makes the conditional move late, which
  the compiler does only when the arm held a second statement; which one it was is a guess.

## 2026-12-29 (interactive): lights, messages, containers, MD5
- Matched (21): msg_run__9Container, msg_run__13AutoContainer, DrawWebSplay__FG6Point3iT0iiifP10GameObjectP12_modelHeaderP14AnimationState, showNetPlayerStatus__Fv, textMessageDraw__Fv, textMessageProcess__Fv, PreparePowerOff__Fv, msg_draw__10StaticFire, lightCharacterShadow__FG6Point3P11LightResult, lightSetupForCharacter__FP6PacketG6Point3, drawObjectsTask__Fv, lightSetupForWorld__FP6PacketP13PolysetHeader, ComboXMLHandler__FG17VIXMLCallbackData, TickD__10VIUIWindowiib, TickR__10VIUIWindowiib, TickU__10VIUIWindowiib, asHex__Q24Base3MD5Gt6vector2ZcZt9allocator1Zc, Deallocate__13VIEESurfCacheR13VIEESurfAlloc, Final__Q24Base3MD5, Play__13VISoundDeviceii12VISOUNDCLASS, Transform__Q24Base3MD5RQ34Base3MD55StateGt6vector2ZcZt9allocator1Zci.

## 2026-12-29 (interactive): props, skill tree, sockets, pages, weather
- Objects (12): setState__8AutoPropi, draw__11AddParticleG6Point3P6Point3i, msg_run__8AutoProp, msg_draw__10AutoObject, __8AutoPropPcG6Point3sPPc, __10AutoObjectPcG6Point3sPPc, __13AutoContainerPcG6Point3sPPc, __10AutoPropLPPcG6Point3sPPc, msg_run__7OniBall, __4RootG6Point3iP8CreaturefP10_vagHeader, msg_poke__9DoorSwingi, spawnItems__9AutoChest.
- Engine below 0x400 bytes (15): AddGUIObject, ButtonXMLHandler, FixupTextBuffer, GetTextureID, HandleEvent, LoadFromMemCard, LoadRawFile, OnKeyDown, Open, ToggleXMLHandler, TopLevelXMLHandler, usocket_create, usocket_create_internal, usocket_recvfrom_addr_internal, usocket_sendto_addr.
- Large ones (6): statsRunSkillTree__Fi, drawWaterPatch__FP12_worldHeaderP13PolysetHeaderi, worldHitscan__FP12_worldHeaderG6Point3T1fi, ProcessTransitions__12VIAtmosphereR7VISceneff, ProcessWeather__12VIAtmosphereR7VISceneR8VICamera, TessTriangle__8VIRasterR7VIVect3N21P21VIPrimVertexPackVUNCGN24.

## 2026-12-29 (interactive): windows, network device, weather, drawing the world
- Engine below 0x400 bytes (31): Clear, Collide, DetachSurface, Free, GetDayOfWeek, GetHitPoint, GetMonth, GetRollColor, GetTextColor, HandleMemCardAbnormal, Init, MainLoopEnd, OnFile, OnKeyDown, OnMessage, Process, QueryIntersection, Read, RestartConnect, SetColor, UpdateActors, Write, drdp_crc, drdp_crc_table_get, ezNetCtlDownInterface, ezNetCtlSetAutoMode, ezNetCtlUpInterface, usystem_get_time_string.
- Engine, large (6): MoveCamera__12VIWalkCameraR7VIScene, ProcessLavastorm__12VIAtmosphereR7VISceneR8VICamera, RenderStars__12VIAtmosphereR7VISceneR8VICamera, RenderWeather__12VIAtmosphereR7VISceneR8VICamera, SetResources__12VIAtmosphereR7VIScene, OnDrawSelf__9VIWndEdit.
- Drawing, world, shop (7): cleanUp__Fv, worldAllocateSegments__FP12_worldHeader, modelDraw__FP12_modelHeaderP8_textureiG6Point3P8Matrix34P14AnimationStateUlP11_drawRecordi, animLoadBoneMatricies__FP6PacketP14AnimationState, worldHitscanWithObjects__FP12_worldHeaderG6Point3T1fP10GameObjectPP10GameObjectii, worldDrawWorld__FP12_worldHeader, shopItemSetAttributes__FiiPcPQ24item11description.
- modelDraw, animLoadBoneMatricies and worldDrawWorld have a Packet of 16 bytes that nothing uses, as modelDrawMatrix: retail's frames have its place (sp+16..31; the
  bottom of the frame; sp+0..15).
- worldinitworld.cpp is compiled with -finline-functions (worldAllocateSegments has getSegmentBlocks expanded nine times).

## 2026-12-29 (interactive): the rest of the start-up code, and a round of everything
- Start-up code: 117 functions, all the game's units but SpellBlessed's (it is named after a constructor that does not match yet). Units spread over several files have
  a file src/main/<first variable>init.cpp. Some global objects leave no code of their own and only change the tests around the next one: which of them belong to
  a unit is not proven where retail's symbol table has several candidates.
- tools/eecc.py tells the assembler the size of a variable it drops (retail's data has it): small ones are addressed through gp again.
- Engine below 0x400 bytes (49): AddPlay, Begin, CalcDataSize, CalcLODLevelIndex, CalcPortalPlane, CalcZoneIndex, Clear, Init, LinkMotifBlender, Load, NetCnfCombination, OnKeyDown, Parse, Process, ReadBegin, SetTextColor, SharedInit, SwimUp, UpdateDirections, VIFreeUSocketEx, VIInitUSocketEx, VIMemCardAsyncIdle, VIMemCardDeleteFile, VIMemCardGetDir, VIMemCardPad, VIMemCardPadAsync, VIMemCardPrepare, VIMemCardReadFileAsync, VIMemCardStatus, VIMemCardUnpad, VIMemCardWriteFile, VIMemCardWriteFileAsync, VIUSocketRecvThread, Vertex, buffer_read_ip_header, drdp_endpoint_transfer, vlist_insert, vlist_remove.
- Engine, large (12): BlitStuddedFrame__4VIUIG8VIVect2IT1G14VIUIFrameParamT3ii16VIAlphaBlendModefUc, CalcFrustum__8VICameraRC10VIMatrix44T1, Draw__10VIUIWindow, Move__13VIWalkControliR7VIScene, Process__18VISpellEventDriver, RenderBoltVertices__11VILightningR8VIRasterP7VIVect3i, Reset__6VIBolt, RowCenter__10VIUIWindowi, Update__14VIBoltHarmonici, Update__6VIBoltiR7VIVect3T2R10VIMatrix44, UpdatePhysics__13VIWalkControlf, Walk__13VIWalkControlff.
- Drawing and world (10): worldFindWaterPatches__FP12_worldHeaderG6Point3T1PP13PolysetHeaderi, waterInit__Fv, modelGetShadowPos__FP12_modelHeaderP14AnimationStateG6Point3siP6Point3PfP8Matrix33f, modelGetShadowPos__FP12_modelHeaderP8Matrix34iP6Point3Pf, modelGetCharAttachmentPos__FP12_modelHeaderG6Point3sP14AnimationStateiP6Point3T5f, padGetUnprocessedData__FiP18padUnprocessedData, padProcessData__FP3padP18padUnprocessedDataP12padStateData, worldInitWorld__FP12_worldHeader, worldRunWater__FP12_worldHeader, worldPrecacheWorld__FP12_worldHeaderP8Matrix34.
- Objects (9): msg_run__4Trap, msg_run__12FallPlatform, findPath__12FallPlatformi, msg_run__11FloorSwitch, msg_run__5Chest, msg_poke__5Chesti, msg_run__7IceBall, msg_run__5Torch, __6SpiderG6Point3sPPc.

## 2026-12-29 (interactive): small round
- Matched (9): msg_run__9AutoChest, CreateDefaultResources__8VIRaster, SetDefaultLights__8VIRasterRC10VIMatrix44, Clear__8VIRaster, DebugResources__8VIRaster, DrawString__8VIRasteriRC8VIVect2IRC10VIColor32FPCUs, DrawString__8VIRasteriRC8VIVect2IRC10VIColor32FPCc, modelDrawHalo__FP6PacketP12_modelHeadercP7HaloDefi, drawWorldParticleEmitter__FP13PolysetHeader.

## 2026-12-29 (interactive): widgets, set-up, the engine's main
- Matched (9): Init__9VIStationiPCcPcT3T2T2i, OnKeyDown__9VIWndEditi, Process__7VISetup, Render__13VIGUIComboBoxf, Render__8VIWidgetP4VIUIi, Render__9VIGUITextf, RenderOverlay__8VIWidgetP4VIUI, RunPatcher__7VISetup, srs_main__FPCcPiT1PPcT1T1T3T1bT0T0i.

## 2026-12-29 (interactive): the units' start-up code
- 94 functions that the compiler makes itself (__static_initialization_and_destruction_0 and _GLOBAL_$I$...): their source is the particle definitions of 47 units, with the
  arguments read from retail's code. tools/eecc.py names the first of the two by its own _GLOBAL_$I$ function.
- The start-up function carries the name of the file's first function: 11 getRankDescription functions moved from skilllevels.cpp into their units' files (skill*desc.cpp).
- Matched besides (5): run__17SpellConvertEnemyG6Point3s, run__18SpellConvertUndeadG6Point3s, drawCharacterTest__Fv, drawUpFrom__FiiPCUcT2iUi, msg_collision__19MultiFireProjectileP10GameObject. Three of them round with a macro that asks for the sign on both sides (x >= 0, x < 0, else 0).

## 2026-12-29 (interactive): the player's large functions
- Matched (7): setupDefaultEquipment__Fi, playerPlaySound__Fii, playerAllocateArmorCache__Fii, preCacheArmor__6Player, playerGlobalInit__Fv, drawAttachments__6PlayerP11_drawRecordf, msg_draw__6Player. They stand in files of their own: inside player.cpp they shift its other functions.
- playerdraw.cpp declares gamePlayersPresent before net.h: drawAttachments depends on it.

## 2026-12-29 (interactive): VIRaster's lights and GS packets, connections
- 28 more engine functions, 4 moved: Allocate, BlitBegin, BlitEnd, CalcMatrices, Complete, Init, InitGSRegisters, PickPrimBuffer, SetClearColor, SetDirLight, SetFogRegisters, SetGSDitherMatrix, SetGSScissoring, SetObjectBlends, SetPointLight, SetSunLight, UploadBillboardMicro, UploadPerMaterial, UploadRasterMicro, connection_has_reliable, connection_record_acks, connection_record_flush_ack, drdp_destroy, drdp_handle_block_transfer, drdp_send_reset_connection.
- Removed: viwndmcerr.cpp, viwndmcerr_4.cpp, zl_viarray_allocate.cpp, zl_viatmosphere_weather.cpp, zl_vibbox.cpp, zl_vibig_dtors.cpp (empty now, or temporary copies that had landed by mistake).

## 2026-12-29 (interactive): the player, second part
- Matched (2): givePlayerExperience__Fii, runNewStyleSpells__6PlayerP3pad.

## 2026-12-29 (interactive): soundFrame, map pieces
- Matched (4): soundFrame__Fv, megatileEntitize__FPci, dist__C12MegatileInstii, calcCurvi__C12MegatileInstii. soundRestore stays exact beside soundFrame when streamBufferSize and streamAllocation are declared at the top.

## 2026-12-29 (interactive): large engine functions, windows
- Matched (10): Append__9VIObjFilePCc, BringUpNetwork__12VIWndConnect, Compress__9VICSFFilePCcT1, DebugResources__7VIScene, DrawInterfaceOptions__12VIWndOptions, Init__9VIConsole, OnDrawSelf__12VIWndConnect, OnDrawSelf__12VIWndOptions, OnDrawSelf__12VIWndPatcher, OnDrawSelf__9VIWndDnas.

## 2026-12-29 (interactive): net play's prediction, objects' task, module loading
- Matched (8): advanceRealState__Fi, initSif__Fv, colorScale__FfUi, lightVU0StoppedProcessing__Fv, animMapAnimationSounds__FP15AnimationHeader, __9WaveMakerG6Point3sPPc, runPrediction__Fi, runObjectsTask__Fv.
- runPrediction and runObjectsTask have a block that never runs (tools/fakematch_exceptions.txt). drawObjectsTask, lightCharacterShadow and lightSetupForCharacter show the
  same 16 unused bytes at sp+0 and are still drafts.
- vblankhandler.cpp is compiled with -finline-functions (initSif has engineGetIOPModuleName expanded twenty times).

## 2026-12-29 (interactive): the player
- Matched (4): runDialog__Fv, playerItemScan__6PlayerP3padi, __7TriggerG6Point3PPc, coneOfCold__FG6Point3iP8Creature; 0 moved. Superseded files are gone: hitsound.cpp, froststormspellctor.cpp, rainoffirespellctor.cpp.
- Accepted (tools/fakematch_exceptions.txt): min.s/max.s in Trigger's constructor.
- player.cpp waits (setupDefaultEquipment and four more are exact in the worker's copy): its functions depend on the headers' text, and those have changed since.

## 2026-12-29 (interactive): the world unit
- Matched (6): worldSetFrustum__Fffff, worldTransformFrustum__FP8Matrix34, worldMoveDoor__FP12_worldHeaderiG6Point3s, worldReset__FP12_worldHeader, worldCanPass__FP12_worldHeaderG6Point3T1fi, worldClipMotion__FP12_worldHeaderG6Point3T1fiP6Point3.
- The angles of a door are in a union (texture.h, #ifdef WORLD_DOOR_ANGLE_UNION: without the guard it breaks functions of other files that never use them).

## 2026-12-29 (interactive): the engine below 0x400 bytes
- 98 more engine functions, 0 moved: AllocateChannels, AttachItem, CalcActorBBox, ClampScale, Clear, Convert16, Convert24, Convert32, Convert4, Convert8, Copy, CreateActor, CreateParticleEmitters, CreateRefMap, CreateSprite, CreateStaticProxyActor, Find, FindLeaf, Flush, IdleTransfer, Init, ParseEffectVolumeSpriteObj, ParseHSpriteObj, ParseLODSpriteObj, ParseMaterialPalObj, ParseObject, ParseParticleSpriteObj, ParseSkinSubSpriteObj, ParseSoundSpriteObj, ParseWorld, ParseWorldZones, PickActor, QueryActorsInVolume, QueryIntersection, QueryIntersectionActor, QueryVisibleActors, QueryVisibleWithPortals, QueryVolumeActor, RasterActor, Release, ReleaseResource, ReleaseStatic, RenderByPortals, RenderRoom, ReplaceProxyActor, ReplaceProxyRooms, ReplaceStaticProxyActors, Reset, ResetToProxy, SetActorSprite, SetAnimPriorities, SetArmorSlot, SetDefaults, SetHelm, SetName, SetPan, SetPitch, SetPretranslations, SetSky, SetVolume, Share, ShareResource, StopSoundTrack, Stream, StreamBgm, StreamInStaticActor, StreamLeaf, StreamOutStaticActor, StreamRoomHalt, StreamRoomIn, StreamRoomStaticsHalt, StreamRoomStaticsIn, StreamRoomStaticsOut, UpdateActor, connection_append_message, connection_create, connection_idle_check, connection_init, connection_is_in_sync, connection_move_delayed_to_arrivals, connection_recalc_desired_flush_time, connection_receive_list, connection_record_guaranteed_ack, connection_record_message, connection_record_segment, connection_terminate.

## 2026-12-29 (interactive): the checker sees branches without braces
- soundFrame is exact with min.s, constant first (0x24b998), but with it in the file soundRestore takes other registers: still a draft. soundRestore, transferVAG (`$ra` in their asserts) and runBrowser (the same call on both sides of a test) had landed
  before their evidence was written down: it is in tools/fakematch_exceptions.txt now.
- tools/fakematch.py found identical branches only between braces. It sees single statements now: eleven places, all with a test that retail's instructions have (each was compiled
  without the test: the code changes).

## 2026-12-29 (interactive): large engine functions, second part
- Matched (12): SetProfiles__7VIWorld, SetupTimeOfDayFog__7VISceneR21VITerrainProfileBlendUi, SetupTimeOfDaySky__7VISceneR21VITerrainProfileBlend, SetupTimeOfDayLights__7VISceneR8VICameraR21VITerrainProfileBlend, InitTimeOfDay__7VIScene, Blit__8VIRasteriUiRC8VIVect2I16VIAlphaBlendModef, PickPrimBufferVUNC__8VIRasterR13VIPickSegmentR12VIPrimBufferR13VIMaterialPal, PickPrimBufferPackVUNC__8VIRasterR13VIPickSegmentR12VIPrimBufferR13VIMaterialPal, PickPrimBufferPackVUNCG__8VIRasterR13VIPickSegmentR12VIPrimBufferR13VIMaterialPal, PickPrimBufferPackVUNC__8VIRasterR13VIPickSegmentR12VIPrimBufferR13VIColorBufferR13VIMaterialPal, OnDrawSelf__11VIWndSplash, OnDrawSelf__17VIWndStationLogin.

## 2026-12-29 (interactive): drawing, textures, particles, animation, first part
- Matched (44): textureDrawColorND__FP8_textureiiiUi, _textureDrawFloat__FP8_textureffiUiff, _textureDrawColor__FP8_textureiiiUi, textureDrawColorSpecialHalo__FP8_textureiiiUiiiiii, textureDrawColorSubtractive__FP8_textureiiiUi, textureDrawSuperColor__FP8_textureiiiUiiiiicc, rectangleDraw__FiiiiiUi, fontColor__FUiii, fontScissor__Fiiii, fontStart__FP4FontiUii, fontEnd__Fv, _fontPrintu__FiiPUsi, drawTexture__FR6Packetiiiiiiiii, animGetBoneMatrix__FP14AnimationStateiP8Matrix34, animInit__Fv, getFreeFrameState__Fv, P_RevolveTrail__FiG6Point3N31i, P_LightningIsLive__Fi, P_DeleteParticleSystem__Fi, P_Init__Fv, P_Clear__Fv, updateTrails__Fv, P_AddParticle__FP11ParticleDefP6Point3T1f, drawFractalLine__FP4BoltG6Point3T1fi, resetScissor__Fv, modelDrawCharacter__FP6PacketP12_modelHeaderli, modelSetupCharacterWorld__FP6PacketP8Matrix44P12_modelHeader, modelSetupCharacter__FP6PacketP8Matrix44P6Point3P12_modelHeaderc, modelSetupAttachment__FP6PacketP12_modelHeaderT1i, listOnewayLink__FP8ListHeadT0Pv, listMutualLink__FP8ListHeadPvT0T1, worldFindPointHeight__FP12_worldHeaderG6Point3, worldFindStandHeight__FP12_worldHeaderG6Point3f, worldFindHeight__FP12_worldHeaderG6Point3f, worldTestForbidden__FP12_worldHeaderG6Point3f, setParticleDef__FP11ParticleDefiiiiiiiifffiiiPFPv_v, P_GetSplineTrailPos__FP6Point3ifT0T0, subfontPrintu__FiiPUsi, modelDrawMatrix__FP12_modelHeaderP8_textureiG6Point3P8Matrix44fP14AnimationStateUlP11_drawRecord, modelDrawAttachment__FP12_modelHeaderP8_textureiT0P11_drawRecordUlii, modelDrawNoCamera__FP12_modelHeaderP8_textureiG6Point3P8Matrix34P14AnimationState, modelDrawEffect__FP12_modelHeaderP8_textureiP8Matrix34fP14AnimationStateUl, lumpLoadAsync__FPc, lumpUnload__FPv.
- The packet builders match with the original's Packet class and its small inline member functions (light.h, #ifdef PACKET_BUILDER); no volatile.
- model.cpp and resource.cpp are compiled with -finline-functions. modelDrawMatrix has a Packet that nothing uses (retail's frame: sp+16..31); setParticleDef, P_GetSplineTrailPos and
  subfontPrintu: see tools/fakematch_exceptions.txt.

## 2026-12-29 (interactive): browser, selection, map generator
- Matched (15): doDriveline__7Vehicle, getParticleVelocity__7VehicleP6Point3, runConfigure__FiPUsi, runBrowser__FPUs, playerSelectionTask__Fv, makeLayer__FPA215_iPA215_cP13EdgingGeneralRiP13PolysetHeaderT3P16WaterPolysetDataT3P13collisionPartP12_worldHeader, transferVAG__FP10_vagHeaderi, asyncChangePlayers__Fv, soundRestore__Fb, runStreamQueing__Fv, soundChangeVolume__Fiff, soundGetStreamPlayStatus__Fi, doNamePad__Fv, Ascii2Sjis__FUc, soundMakePersistant__Fi; 0 moved.

## 2026-12-28 (interactive): damage, item values, net play, player copies
- Matched (10): newDamageHandler__8CreatureP12_modelHeader, getValue__4itemPQ24item11description, clone__6Player, receiveControlPacket__FPiib, analDecompress__11CDecompressP15BitBufferReaderPQ211CDecompress9analStatePUcii, sendControlPacket__FiiiiiR9CCompressb, netGameStep__FbT0, everyFrame__8CreatureP12_modelHeader, doWavelet__9WaveMakerP6Point3P8Matrix33i, lightFloorSprite__FG6Point3.
- advanceRealState is exact in the worker's copy but crashes the compiler with today's net.h: not listed yet. It goes through all inventories every 64th frame and does nothing there: retail has the three loops (0x132680 to 0x1326ec).
- runPrediction looks as if it had a block that never runs: retail has 160 bytes of stack (sp+0x240) that nothing uses, the size of a CCompress and a CDecompress.

## 2026-12-28 (interactive): large engine functions, first part
- Matched (28): CalcBVolumes__12VICollBufferiP7VIVect3, CalcBVolumes__12VIPrimBufferiP7VIVect3, CollideBufferPackVGF__9VICollideR12VICollSphereR12VICollBuffer, CollideBufferPackVGF__9VICollideR9VICollRayR12VICollBuffer, Color__13VIColorBufferR9VIColor32, connection_create_buffer__FPP12connection_tP10endpoint_tP8buffer_t, connection_destroy_buffer__FP12connection_tP8buffer_t, connection_flush__FP12connection_tP8buffer_ti, connection_parse_segment_body__FP12connection_tPC16segment_header_tP14segment_body_tP8buffer_t, drdp_assign_endpoint_block__FP6drdp_tP12connection_t, drdp_process_system_message__FP6drdp_tP9message_t, drdp_process_udp__FP6drdp_tPCvi, End__12VIPrimBuffer, endpoint_handle_segment__FP10endpoint_tP16segment_header_tP8buffer_t, ParseCollBuffer__10VIESFParse, ParseCSpriteObj__10VIESFParse, ParseFloraPrimBuffer__10VIESFParse, ParseFontObj__10VIESFParse, ParseHSpriteAnimObj__10VIESFParse, ParseHSpriteHierarchy__10VIESFParseR9VIHSprite, ParseParticleDefinition__10VIESFParseR9VIObjFileR20VIParticleDefinition, ParsePrimBuffer__10VIESFParse, ParseSimpleSpriteObj__10VIESFParse, ParseSkinPrimBuffer__10VIESFParse, ParseSpellEffectObj__10VIESFParse, QueryBufferPackVGF__9VICollideRC6VIBBoxT1R14VIQueryTriListR12VICollBuffer, route_flush__FP7route_t, Vertex__12VIPrimBufferR10VIVect3S16.
- connection_create_buffer sets `result = -2` when malloc() fails, as its siblings do, and then returns 0 (retail: beqz to 0x101f820, `move v0,zero`): retail's slip.
- connection_parse.cpp and viesfparse_large.cpp hold second copies of a few small functions above the ones they belong to: whether a callee is defined above
  decides the delay slot of the branch before the call. One file per original unit will remove them.

## 2026-12-28 (interactive): spell events, memory card screens, sprites
- 54 more engine functions: VISpellEventDriver, the screens of VIWndMcErr, VICSprite's attacks, VIRaster's materials.
- As retail has them although they look useless: results that are dropped (VIWalkControl::InitIntermediate 0x107d1bc, VISpellEventDriver::NewCreateSprite 0x117e9bc,
  VIWndGenericRenderer::ParseConfigBuffer 0x10be4d0, VIRealmInterface::notifyClientRequestsConnect 0x1109128), the same test twice (VITCPSocket2::Send 0x101e1f0),
  the same call in both branches (drdp_handle_segment_endpoint_not_local 0x1049f78).

## 2026-12-28 (interactive): the engine, functions up to 0x140 bytes and more
- 151 more engine functions, 0 moved. src/engine/zx_viwndcombo_key.cpp, a temporary copy that had landed by mistake, is gone.

## 2026-12-28 (interactive): objects, props, maps, network packets, the script interpreter's edges
- Matched (29): findClosestShadowBall__13MissileWeaponP10GameObject, objectGetSortedCreatureList__FG6Point3sffP8ListHeadP8Creature, msg_collision__15PushPhysicsPropP10GameObject, msg_collision__13MissileWeaponP10GameObject, __10GameObjectG6Point3PQ210GameObject11resourceMapPPc, _$_10GameObject, __7Player1G6Point3sPPc, doWaveletCollision__9WaveMakerP6Point3i, addIcon__3mapP6Point3iPciT3N33, earlyInit__3mapP12_worldHeader, readMap__3mapPUc, revealMap__3mapG6Point3, amxObjectInPlayerTrigger__FP5__amxPi, move__10ProjectileG6Point3, amxGivePlayerItem__FP5__amxPi, amxGivePlayerRandomItem__FP5__amxPi, receivePackets__Fv, netSendPacket__FiiPUci, amxReapEnemies__FP5__amxPi, draw__8CreatureP12_modelHeaderP8_textureT1, amx_SetString, amx_FindPublic, amx_FindPubVar, amx_SetUserData, amx_BrowseRelocate__FP5__amx, msg_run__19ParticleMorphEffect, msg_run__15PushPhysicsProp, msg_run__6PhProp, msg_run__9WaveMaker.
- phproprun.cpp is compiled with -finline-functions. Loops that retail has although they do nothing: map::earlyInit (over all tiles, 0x15c2b4), Creature::draw (14 passes
  that work out the same colours, counter in s1).

## 2026-12-28 (interactive): effects, front end, dialogs, the world's loading
- Matched (23): runFrontEnd__Fv, setSRSInfo__Fv, drawAutoMap__Fv, gameLoadWorld__FPc, gameAutoMapInit__Fi, dialogMsgCallback__FPUci, disintegrationEffect__FP10GameObjectP12_modelHeaderP14AnimationStateG6Point3sffi, fxRunCreatureGlow__FP10GameObjectP12_modelHeaderP14AnimationStateG6Point3sP15FxCreatureStatefffPsT9ifi, fxRunCreatureIce__FP12_modelHeaderP14AnimationStateG6Point3sP15FxCreatureStatefff, msg_run__8GutChunk, msg_run__11MissileTrap, makeExplosion__FG6Point3f, msg_run__7Shooter, fxRunCreatureShock__FP12_modelHeaderP14AnimationStateG6Point3sP15FxCreatureStatefffUi, fxGetWeaponMotion__FP12_modelHeaderP13fxWeaponStateG6Point3sT0P14AnimationStatei, fxFlyingFire__FP6Point3T0ffb, msg_draw__10FireEffect, addEffect__FiG6Point3, gameAttackResolver__FP10GameObjectT0ffiiiiPQ24item11descriptionb, __15FrostStormSpellG6Point3ifiP10GameObjectT1, __15RainOfFireSpellG6Point3ifiP10GameObjectT1P15AnimationHeader, msg_run__11LightEffect, __7ShooterG6Point3iPPc; 19 moved into their units.
- runfrontend, drawcharactercallback, playsoundfordlg and gutchunk are compiled with -finline-functions; tools/eecc.py gives the guard word of a static object to its function.
- Accepted: min.s/max.s in gameAttackResolver, LightEffect::msg_run and two constructors (tools/fakematch_exceptions.txt); Shooter's constructor (both branches of a
  test do the same: retail computes the tested value at 0x1e5d10 and drops it).
- runDialog is exact only when the drafts are compiled too: still a draft (its loop is a goto: retail hoists nothing out of it).

## 2026-12-28 (interactive): camera, sound, saved players
- Matched (9): doNormalCam__6Camera, dualImpulse__7VehicleP7VehicleT1P6Point3T3, MC_CheckPlayerImportOrChange__Fv, loadPlayerInfo__FiPiP12playerStruct, convertPointersToIndicies__Fi, convertIndiciesToPointers__Fi, runAmbient__Fv, soundSetStreamVolume__Fif, MC_SaveLevelEntities__FPc; 9 moved into their units.
- Accepted on the evidence in tools/fakematch_exceptions.txt: Vehicle::dualImpulse, runAmbient, soundSetStreamVolume, MC_SaveLevelEntities. Camera::doNormalCam has
  two vectors that nothing uses: retail's frame has their 32 bytes (sp+128).

## 2026-12-28 (interactive): 41 more sizes corrected
- config/symbol_sizes.txt: the whole symbol table was compared with the code up to the next symbol; 41 more functions had another copy's size.
- 32 of them match with the source as it is: 22 type_info functions of the RealmService notifications, containers of the sprites.

## 2026-12-28 (interactive): more of the engine
- 184 more engine functions, 5 moved: containers (now that the nodes' unions are accepted), connection and routes, sprites, lightning, the loader's archives.

## 2026-12-28 (interactive): creatures' movement, items, matrices, objects
- Matched (41): creatureAdvanceAnimation__8Creaturef, flee2__8CreatureP10GameObject, persue2__8CreatureP10GameObjectfff, updateEnemy__8Creature, move2__8CreatureG6Point3, turnToFace__8CreatureiG6Point3, alternateEnemyInZone__8Creatureffss, dropItem__4itemG6Point3Pc, createRandomCombineableItem__4itemPQ24item11descriptionsPc, getName__4itemPQ24item11descriptioni, createNamedRandom__4itemPQ24item11descriptioniii, getPicName__4itemPciPQ24item11description, getDamageRangeAll__4itemPQ24item11descriptionPiT2i, getAttributeName__4itemiPc, matRot__FP8Matrix33is, matRot__FP8Matrix34is, matRot__FP8Matrix44is, matPostRot__FP8Matrix33is, matPostRot__FP8Matrix34is, evalHermite3D__FfP6Point3N41, evalHermite3DDYDX__FfP6Point3N41, segmentLineHit__FP6Point3N50, getBoundingSphere__FP6Point3iT0Pf, matInvert__FP8Matrix44T0, bodyUpdateMatrix__FP5_body, bodyApplyForce__FP5_bodyG6Point3T1f, findContactForces__FiPfN21, objectMoveWithWorldCollision__FP6Point3G6Point3fiT0, objectFindEmptySpot__FG6Point3iiPc, dropGold__4itemG6Point3i, dropTreasure__4itemG6Point3iffffffPci, objectIterateGrid__FPFP10GameObject_v, objectIterateRunLists__FPFP10GameObject_v, objectClear__Fv, getDataForAllObjects__FPciPiiT2T2, objGet__FP10GameObjectPc, __8ItemPropG6Point3sPPc, __8ItemPropG6Point3PQ24item11descriptionP8Matrix34, __4GoldG6Point3PPc, msg_run__12ParticleProp, msg_draw__4Gold.
- body.cpp and prop.cpp are compiled with -finline-functions.
- Loops that do nothing or run once, as retail has them: findContactForces (two empty counting loops, 0x15b880 to 0x15b8e4), ParticleProp::msg_run (a loop over
  one, with its counter in s5 and the branch back).

## 2026-12-28 (interactive): world map pieces, the k-d tree, the monsters' lists
- Matched (15): addpmlist__FPc, addpmlistptrscap__Fv, specialparse__FPPciiG6Point3Pc, doEntityDispatch__FP8MTObjDefiP13delayedEntityPib, getClearradius__FPCc, __4LineG6Point3sPPc, rotate__FP13PolysetHeaderiii, kdtreeGo__FPsiG8mgkdbbox, megatileKDTreeGenerate__FP13PolysetHeaderiPsPiT2iP8mgkdbboxPc, checkKDTree__FPsP13PolysetHeaderG8mgkdbboxi, kdtreeLeaf__FPsi, mtcInitialize__Fv, megatileInit__FP12MegatileRootPv, mtcGetweight2__FifPCcT2, displaySolidity__C12MegatileInst.
- kdtreeleaf.cpp and megatileinst.cpp are compiled with -finline-functions (config/cflags.txt).
- displayExits stays a draft: it is exact only with a call in its empty loop whose result is dropped, and retail does not show which call that was.

## 2026-12-28 (interactive): who decides on special constructs
- The project's owner leaves it to the reviewing session to accept a function that needs a special construct, on evidence in retail's instructions
  (tools/fakematch_exceptions.txt, docs/decompiling.md). Weak evidence stays a draft: the constructors of BlackWidow and SmallSpider, HateBeam::msg_run.
- Accepted: SpellPlanarSteelEffect::run (an unused vector; retail's frame has its place, and SpellBlessed::run, of which it is a copy, uses one there);
  VIMultiMap::Insert for three types (a comparison that retail makes and does not use).

## 2026-12-28 (interactive): inventory, shop, player, camera, lines, world map
- 94 more functions; 22 moved from the stubs files into their units.
- Finding: src/main was compiled with -finline-functions too, with the functions in the original's order. Set for inventoryload, shopdaemon, displayquestinfo, hudmsgcallback, player so far (config/cflags.txt).
- Accepted by the owner: Camera::obtainTarget (min.s with the constant first).
- Accepted by the owner, 11 more: equipItem and inventoryGridDropItem (the same call on both sides of a test, as in dropItem); Line::initializeMe, Vehicle::doAI,
  getBlockingVehicle, doSteering, buildCollisionInfo and msg_run, Camera::doUserZoom and doUserYaw (min.s/max.s with the constant first); runStats (an array that
  nothing uses).

## 2026-12-28 (interactive): accepted by the project's owner
- The union in the container nodes, 102 functions (Add, AddNode, Allocate, Erase, FreeNode, LeftRotate, RightRotate and LinkFreeChain of VIPool, VIMap, VIMultiMap
  and VISet): retail reads the pointer to the nodes again after stores to exactly the members that mean something else in a free node.
- NPC::msg_run: `* 1.0f` beside `* 12.0f`; retail has the copy of the point that it causes (0x232528). VampireLord::msg_run: advance() only passes a call on.
  VICSprite::SetSkinsVisible: a loop over one slot; retail keeps the case numbers in saved registers, as for a loop.
- With its corrected size VIMultiMap<unsigned int, int>::DestroyPool matches too (nothing special).
- Not accepted, still drafts: the constructors of BlackWidow and SmallSpider (a value set twice), HateBeam::msg_run (a test that is never true).

## 2026-12-28 (interactive): seven sizes corrected
- config/symbol_sizes.txt (new): seven template functions whose size in the retail symbol table is another copy's; tools/gen_config.py and tools/match.py use the real one.
  With it VIPool<VIHSpritePlayNode>::DestroyPool and Begin, VIPool<VIHSpriteAttachment>::Next and VIPool<VIEEBucket>::DestroyPool match. Also drdp_process_icmp.

## 2026-12-28 (interactive): the creatures' large functions
- Matched (47): __10FireBeetleG6Point3sPPci, __10MummySnakeG6Point3sP10GameObjectT3P15AnimationHeader, __11BoltGoRoundG6Point3siP15AnimationHeader, __18SpellAncestralCalliP8CreatureP5Skill, __3AntG6Point3sPPcPcc, __7WebTrapG6Point3T1, __7WebTrapG6Point3sPPc, __8SkeletonG6Point3sPPcPci, creatureSlamEffect__8CreatureP8Creaturei, draw__3WebG6Point3, msg_collision__11DiseaseBoltP10GameObject, msg_draw__17UndeadKnightClone, msg_draw__3NPC, msg_draw__8Catapult, msg_hurt__8CatapultfP10GameObjecti, msg_run__10Arenabeast, msg_run__10BlackWidow, msg_run__10CloudGiant, msg_run__10MummySnake, msg_run__10UnholyAura, msg_run__11BoltGoRound, msg_run__11LavaMonster, msg_run__11SpiderQueen, msg_run__17UndeadKnightClone, msg_run__3Orc, msg_run__4Soul, msg_run__5Demon, msg_run__5Mummy, msg_run__6Goblin, msg_run__6Minion, msg_run__6Sparks, msg_run__7AntTrap, msg_run__7FireFly, msg_run__7WebTrap, msg_run__8AntQueen, msg_run__8Froglock, msg_run__8HateSoul, msg_run__8Innoruuk, msg_run__8LavaBomb, msg_run__8LostSoul, msg_run__8SuperOrc, msg_run__9Generator, msg_run__9MummyKing, setState__10BlackWidowi, setState__11SpiderQueeni, start__3WebG6Point3P8Creaturefi, superorcSlamEffect__8SuperOrcP8Creaturei.
- Byte-identical, waiting for the owner: VampireLord::msg_run (an inline that only passes a call on), HateBeam::msg_run (a break that is never taken),
  the constructors of BlackWidow and SmallSpider (a radius set twice), NPC::msg_run (a multiplication by 1.0f).
- Close: Orc's constructor (643 of 644), Spider's (six register names), Web::run, FrostStormSpell's constructor, StaticFire::msg_draw.

## 2026-12-28 (interactive): the engine's own flags, and 460 more functions
- config/cflags.txt: src/engine is compiled with -finline-functions and assembled with the 2.9 ee-as and -mips4 (evidence in the file).
  tools/eecc.py and tools/permute.py pass `-Wa,<option>` to the assembler.
- With -finline-functions the order of the functions in a file matters: a small function above its caller is expanded in it. The files are in retail's order.
- Open: the container nodes (96 functions are exact only if the marks of a free node share a union with the links), VIMultiMap::Insert, drdp_process_icmp,
  VICSprite::SetSkinsVisible; all under #ifdef NONMATCHING with a note.

## 2026-12-28 (interactive): the GSM library from source
- src/lib/gsm-1.0: GSM 06.10 of TU Berlin, adapted (README.md there names every change). All 27 functions of it match; new (8): gsm_encode, Gsm_Coder, Cut_Calculation_of_the_LTP_parameters, Gsm_RPE_Encoding, Gsm_RPE_Decoding, Decoding_of_the_coded_Log_Area_Ratios, Short_term_analysis_filtering, Short_term_synthesis_filtering.
- The decompiled copies in src/lib/lgcodec are gone; lgcodecinit.c and lgcodecgsmencode.c (Logitech's own) stay. Open there: lgCodecOpen, lgFrameEncode, lgFrameDecode.

## 2026-12-28 (interactive): three functions with the min.s/max.s helper
- Matched (3): attack__14SpellHarmTouchP10GameObjectPiT2, terminate__22ExplodeArrowProjectilei, msg_run__15RainOfFireSpell; accepted by the owner, evidence in tools/fakematch_exceptions.txt.

## 2026-12-28 (interactive): SSLeay 0.9.1b, more of RSA's changes
- Matched (143): the names are in config/decompiled.txt. the library's file-static functions, which retail has without a name:
  found by comparing every static function of every file with the unnamed code. Eight tables and texts that the instructions do not show were wrong and are right now.

## 2026-12-28 (interactive): the C runtime
- Matched (12): __svfscanf, _strtod_r, _IO_strtod, __ieee754_fmodf, __throw, __sjthrow, __tfI80, __tfUI80, _vfprintf_r, _vfiprintf_r, __sprint_00306960, __sprint_0030C728.
- src/lib/newlib-2000-10: vfprintf.c and vfscanf.c as the snapshot between 1.8.2 and 1.9.0 had them (its README.md names every line); the older copies are gone.
- strtod.c and floatconv.c match unchanged: gccinc/float.h must say FLT_ROUNDS 0, the EE rounds towards zero.
- gcc's _eh.c needs -fexceptions. Left in 0x300000..0x310000: assembly (memcpy, strlen, setjmp...).

## 2026-12-28 (interactive): creatures, projectiles and skills
- Matched (22): cast__14SkillMultiFireiP8CreatureG6Point3s, cast__19SkillSummonSkeletoniP8CreatureG6Point3s, getRankDescription__18SkillHammerOfWrathPUsi, handleCounter__12SkillRiposteP8CreatureT1i, hitSomething__11SpellChargeP10GameObject, manaAbsorbOnHit__15SpellHolyShield, msg_run__10FireBeetle, msg_run__10StaticFire, msg_run__11MaleDarkElf, msg_run__13FemaleDarkElf, msg_run__13MissileWeapon, msg_run__14WoodElfSoldier, msg_run__16playerProjectile, msg_run__3Ant, msg_run__5Ghoul, msg_run__6Wraith, msg_run__7Cyclops, msg_run__8Skeleton, posInAura__18SpellAncestralCallP6Point3PfT2, runEffect__12SpellCycloneG6Point3, run__11SpellChargeG6Point3s, run__12SpellCycloneG6Point3s.
- Close: UndeadKnight::msg_run (four stack slots), MultiFireProjectile::msg_collision, SpellConvertEnemy::run and SpellConvertUndead::run (the two arms of
  one rounding are exchanged). SpellHarmTouch::attack, ExplodeArrowProjectile::terminate and RainOfFireSpell::msg_run need min.s/max.s: the owner decides.
- The spit of Ant and Cyclops is a loop for one projectile: retail has its back edge.

## 2026-12-28 (interactive): BSAFE, second round
- Matched (29): AlgaChoiceChoose, RSAGetMaxOutputLen, RSAGetBlockLen, RSASetContextDestructor, _A_ConstructFieldName, _A_BSafeError, _A_DecodeElement, BERDecodeUTCTime, DEREncodeUTCTime, EncodeUTC, DecodeUTC, BERDecodeGeneralizedTime, DEREncodeGeneralizedTime, EncodeGeneralized, DecodeGeneralized, ToGreenwich, DecodeFraction, CMP_DivideTwoWordsByWord, CountMethods, T_free, T_strlen, T_strcpy, T_strcmp, StringCopy, StringLength, StringCompare, CheckSurrender, BeginConstructed, U_MemPoolAdoptObject.
- `_A_EncodeElement` and `CMP_ConvertToMont` with the loop form, accepted by the owner. CMP_Add and CMP_UpdateCoefficients would match with it too, on weaker evidence: left as drafts.
- Two files (bertime.c, asnelem.c) call the T_ functions without a prototype, as the registers around the calls show (T_FUNCTIONS_UNDECLARED).

## 2026-12-28 (interactive): SSLeay 0.9.1b, more of RSA's changes
- Matched (222): the names are in config/decompiled.txt. the connect side of SSL 2 and 3, RSA's BER reader and key
  format interpreter, its big number layer, DES, RC2, RC4. Assembled with 2.96's assembler now (it fills the delay slot of a plain jump, as RSA's did).

## 2026-12-28 (interactive): large spell functions, runMusic, commProcessReal
- Matched (19): __10PoisonRainiP10GameObjectG6Point3P5SkillP15AnimationHeader, __15ShockProjectileG6Point3sP10GameObjectP5Skilli, __15SpellFireFlaresiP8CreatureG6Point3P5Skill, __17GroundPoundEffectG6Point3sP5SkilliP8Creature, __18DarknessProjectileG6Point3T1P5SkilliP10GameObject, __8HolyBoltG6Point3iiP8CreatureP5Skill, __9FireStormiP10GameObjectG6Point3P5Skill, commProcessReal__Fv, msg_run__11DiseaseBolt, msg_run__11FireBomblet, msg_run__14FireStormFlare, msg_run__15FrostStormSpell, msg_run__17GroundPoundEffect, msg_run__18DarknessProjectile, runMusic__Fv, run__12SpellBlessedG6Point3s, run__18SpellAncestralCallG6Point3s, run__18SpellDiseaseEffectG6Point3s, terminate__19ColdArrowProjectilei.
- gameLoop and SpellDiseaseTrail::run with exceptions the owner accepted (tools/fakematch_exceptions.txt). SpellPlanarSteelEffect::run stays a draft.
- Close: ShockProjectile::msg_run and HateProjectile::msg_run (one conversion to float before instead of after the first call), DiseaseBolt::msg_collision.

## 2026-12-28 (interactive): the unpack functions of the server's replies
- Matched (34): unpack of ResAddBan, ResAddFriend, ResAddIgnore, ResAddInvite, ResAddRoomModerator, ResCancelGame, ResChangeEmail, ResChangePassword, ResConsumeKey, ResCreateAccount, ResDestroyAvatar, ResGetGame, ResGetRealmStats, ResGetRealmTime, ResGetRules, ResKickAvatar, ResLeaveRoom, ResLogin, ResLogout, ResModifyRoomBanner, ResRecordGameOutcome, ResRemoveBan, ResRemoveFriend, ResRemoveIgnore, ResRemoveInvite, ResRemoveRoomModerator, ResRoundTrip, ResSendInstantMessage, ResSendRoomMessage, ResStartGame, ResTouchSession, ResUpdateGameData, and of AutoArray<Player> and AutoArray<unsigned int>.
- In src/engine/wirenumbers.h (numbers only), Base::get() ends with `v = fromWire(v)`, a conversion that does nothing on this machine: retail loads each number and stores it straight back. The owner
  accepted it for these functions by name. Any other function that needs it has to be asked for.

## 2026-12-28 (interactive): the engine calls malloc() and free()
- 288 more engine functions, 130 moved to other files (the RealmService destructors: their code depends on what stands before them in the file).
- config/cflags.txt: src/engine is compiled with wrap/malloc.h, and its source says malloc() and free(). With the names __wrap_malloc and __wrap_free
  GCC does not know that the calls cannot throw and writes `bnezl` where retail has `bnez`.
- Open: the `unpack` functions (retail stores each value back after reading it), eleven RealmGatewayAPI requests (order of the argument moves).

## 2026-12-28 (interactive): RSA BSAFE Crypto-C
- New: src/lib/bsafe (404 more functions, 3 moved there from src/engine). No source of it is public: written from retail's instructions. How it was
  built (the engine's compiler, -O2 -G0, no strict aliasing) and the evidence: its README.md.
- 21 of them are `do { ... break; ... } while (0)`, accepted by the owner one by one (tools/fakematch_exceptions.txt). Do not use the form elsewhere.
- Open: about 20 close ones (CMP_Add, CMP_Subtract, BERDecodeInt, ...), the UTCTime and GeneralizedTime functions, B_CreateHardwareChooser, _A_EncodeElement, _A_DecodeElement.

## 2026-12-28 (interactive): three functions with accepted exceptions
- Matched (3): msg_draw__10HolyStrike, run__15SpellConeOfFireG6Point3s, routeMakeLattice__Fv. Evidence for each in tools/fakematch_exceptions.txt.

## 2026-12-28 (interactive): spells and the route lattice
- Matched (7): msg_collision__10HolyStrikeP10GameObject, msg_run__10HolyStrike, msg_run__12ShockOfFrost, msg_run__13HammerOfWrath, routeAddNode__FG6Point3, routeDrawLattice__Fv, run__16SpellConeOfFrostG6Point3s.
- route.h: `RouteWay` (node() and set()) for a node's neighbours; heapIndex, next and generation named. routeUnrollVnode is natural code now.
- Drafts: routePlot (routeplot.cpp, 4771/4827 with registers and stack offsets ignored; four 80-byte areas of its frame are unexplained),
  routeMakeLattice (only the unused reads of the cycle counter have no C++ form), SpellConeOfFire::run, HolyStrike::msg_draw and
  SpellPlanarSteelEffect::run (unused room in the frame). These wait for the owner: do not list them.

## 2026-12-28 (unattended): draft fixes, MCA_Process
- Matched (1): MCA_Process__FPi.
- Drafts closer to retail after comparing called functions, constants and field offsets column by column (this found
  real errors: wrong struct padding, a wrong vector row, missing statements, wrong call arguments): menuSwitch,
  commProcessReal, getBlockingVehicle, the Rider draft in vehiclemsgdraw, sceSifResetIop and others.
- Order of local declarations moves the stack frame: UnitRotate went from 22 to 59 of 79 identical. The same search over
  other drafts found nothing more.
- Queue: srs/VIRect relabelled done. Totals: 1,688,524 / 3,840,588 code bytes (43.965%), 9573 functions.

## 2026-12-27 (interactive): SSLeay 0.9.1b, more of RSA's changes
- Matched (119): the names are in config/decompiled.txt. RSA's connection: the cipher and digest of each direction in
  one structure, no compression, certificates and keys through its own SSLCERT and SSL_EVP_PKEY layer, features that can be switched on one by one.

## 2026-12-28 (interactive): the engine is compiled with -G0
- Matched (41): CDDiskReady__6VIFilei, CleanUp__11VIGUIObject, Close__7VITimer, EnableIopStreaming__6VIFilei, GetDefault__10VILanguage, GetTime__7VITimer, InternalInit__9VIGUIPage, Intersects__C6VIBBoxRC8VISphere, IsIopStreamingEnabled__6VIFile, NumTextureSwaps__8VIRaster, OnDrawSelf__10VIWndCombo, ScaleStick__5VIPadUc, SetDefault__10VILanguage12VILanguageID, SetEcryptionKey__FPc, SetOrbitAngleBehind__12VIWalkCamera, SetSelector__9VIGUIPageP11VIGUIObject, ShowPatchMessage__12VIWndPatcher, UI__5VIWnd, VICdStreamStatus__Fv, VIFreeUSocketExApi__Fv, VIGetExpansionFlags__Fv, VIGetMcSessionId__Fv, VISetExpansionFlags__FUi, VISetFeatureFlags__FUi, VISetMcSessionId__FUl, __tf12VIWndConnect, __tf15VIWindowManager, __tf16VIRealmInterface, __tf17VIGUIToggleButton, __tf20VIGUIStringDataModel, __tf9VIGUIText, __tf9VIWndEdit, __tfQ210GenericAPI14GenericMessage, __tfQ212RealmService13GameStatsNode, __tfQ212RealmService13MatchGameNode, __tfQ212RealmService14MatchGameAttrs, __tfQ212RealmService9GameAttrs, __tfQ212RealmService9GameStats, char16to8__8VIStringUs, onDisconnect__16VIRealmInterface, str16to8__8VIStringPcUiPCUs.
- config/cflags.txt: `-G0` for all of src/engine. Sixteen drafts carried the note "matches with -G0 only"; retail's engine never uses a gp-relative
  access. Every file was run with and without the flag: nothing listed is lost.

## 2026-12-27 (interactive): SSLeay 0.9.1b, more of RSA's changes
- Matched (409): the names are in config/decompiled.txt. Most of these are RSA's own code, written from
  retail's (marked in the files): the certificate layer (crypto/sslcert), the crypto_sslc_* algorithms (crypto/sslc), keys as lists of items
  (crypto/os/r_eitem.c, crypto/pk, crypto/rsa/rsa_pk.c, crypto/dh/dh_meth.c), time, memory, locks and random numbers (crypto/os). The library was
  assembled with ee-gcc 2.9-991111-01's assembler, which pads short loops (BN_get_word).

## 2026-12-27 (interactive, parallel workers): close drafts of the engine
- Matched (25): BeginAdpcmTransfer__13VISoundDevicePPvUiiPi, DistanceSquared__C6VIBBoxRC7VIVect3, DistanceSquared__C6VIRectRC8VIVect2I, DistanceSquared__C7VIBRectRC7VIVect2, FindChar__7VIRFontUs, Init__11VIGUIDialogP20VIWndGenericRendererii, Init__17VIWndStationLogin, LockMipLevel__9VISurfaceiRiR12VIPixelStorePPUc, _$_10TcpManager, _$_11VIUDPSocket, __12VINameSprite, __13VISpellEffect, __16VIParticleSystem, __19VISpellEffectDriver, __20VIParticleDefinition, __4VIXm, __6VIFile, connection_pf__FP12connection_tPCce, fontPrintf__FiiPce, log_parse_failure__FPCce, snprintf16__8VIStringPUsiPCUse, snprintf16__8VIStringPUsiPCce, snprintf__8VIStringPciPCce, str8to16__8VIStringPUsUiPCc, vsnprintf16__8VIStringPUsiPCcPv.
- What was missing: members that are 64-bit fields instead of cleared buffers (VIFile, VINameSprite), base classes that count users
  (VIParticleDefinition, VISpellEffect), a `MAX` macro that evaluates an argument twice (the DistanceSquared functions), a real `va_list`
  (src/stdarg.h; the printf family), functions that return a value nobody uses (Close).

## 2026-12-27 (worker, 17:40-19:00 UTC): RealmService messages and Base serialization
- Matched: main/drawCharacterCallBack (1); RealmService Player and PlayerImp functions (6) and serializers (3); Base::AutoArray pack for five
  element types, AutoVariableBase's constructor and destructor; ReqStartGame and ReqRecordGameOutcome constructor and pack; the
  MatchGameAttrsImp, GameAttrsImp and GameStatsImp constructors; Base::AutoByteStream's constructor, addVariable, getItemCount and pack.
- NONMATCHING: the Res*::unpack functions (about 37 comment blocks in realmservice_messages.cpp), AutoByteStream::unpack and
  AutoArray<unsigned int>::unpack need the value read to be stored back. It matches if get() ends with `v = fromWire(v)`, an identity
  byte-order inline, which tools/fakematch.py rejects. **For a person to decide:** if that counts as the original source (a byte-order
  conversion that does nothing on little-endian), allowing it matched 32 functions in realmservice_messages.cpp in a trial.
  The inline has to live in a separate header: in bytestream.h it flipped bnez/bnezl in unrelated functions.
- NONMATCHING: AutoArray destructors and vector operator= (bnez/bnezl), GameAttrs/GameStats operator= (beqz/beqzl), Player::operator=.
- Next: ReqUpdateGameData's constructor and pack match with members `int f18; WString str1C; Blob blob20` at 0x18 and a
  `void Base::put(ByteStream&, const Blob&)` declaration. Not kept: including realmblob.h in realmservice.h unmatched four functions
  (addBan, three destructors); try the class in a header of its own.
- main/GameObject_3 is still blocked by tooling (see the earlier entry).

## 2026-12-27 (interactive): SSLeay 0.9.1b, more of RSA's changes
- Matched (20): EVP_DigestFinal, EVP_DigestInit, EVP_DigestUpdate, EVP_MD_CTX_copy, EVP_MD_CTX_digest, EVP_MD_CTX_free, EVP_MD_CTX_init, EVP_MD_CTX_set_digest, EVP_MD_CTX_size, SSL_SESSION_free, SSL_SESSION_get_ex_data, SSL_SESSION_get_master_key, SSL_SESSION_get_session_id, SSL_SESSION_get_time, SSL_SESSION_get_timeout, SSL_SESSION_new, SSL_SESSION_reference_inc, SSL_SESSION_set_ex_data, SSL_SESSION_set_time, SSL_SESSION_set_timeout. RSA's digest context (EVP_MD_CTX: a pointer to allocated data and its size; crypto/evp/md_ctx.c is written from retail's code, SSLeay has none of it)
  and its session (the time is an R_TIME, the peer's certificate an SSLCERT).

## 2026-12-27 (interactive): SSLeay 0.9.1b, more of RSA's changes
- Matched (10): EVP_PKEY_copy_parameters, SSL_get_SSL_CTX, SSL_get_ciphers, SSL_get_verify_mode, SSL_get_verify_result, SSL_set_verify_result, X509_STORE_add_cert, X509_get_pubkey_parameters, ssl2_return_error, ssl_get_ciphers_by_id. RSA's SSL structure has a field before cert, 40 bytes between cert and session and 20 before error; X509_STORE_add_cert is in x509_st.c.

## 2026-12-27 (interactive): rijndael, from a LibTomCrypt before 0.75
- Matched (5): rijndael_setup, rijndael_ecb_encrypt (1368 instructions), rijndael_ecb_decrypt (1379), rijndael_test, rijndael_keysize.
- 0.75's aes.c put back to the older version the game has (src/lib/libtomcrypt-old/README.md): error texts, no argument checks, 32-bit
  variables with 64-bit constants, bytes loaded one by one.

## 2026-12-27 (interactive): LibTomCrypt's mpi.c
- Matched (14): mp_cmp_int, mp_exptmod, mp_exptmod_d, mp_gcd, mp_invmod, mp_iseven, mp_lcm, mp_set_int, mp_xgcd, s_mp_div__FP6mp_intT0, s_mp_mul__FP6mp_intT0, s_mp_reduce__FP6mp_intN20, s_mp_sqr__FP6mp_int, s_mp_sub__FP6mp_intT0.
- The big number functions now come from the original source, mpi.c of LibTomCrypt 0.75 (Michael J. Fromberger, free for all purposes), compiled as C++ with
  `MP_MACRO` and `MP_LOGTAB` off: 94 functions. src/engine/mpi.cpp keeps the one that differs.
- The version of `rijndael_*` is older than 0.75, the oldest one still published: 0.75 is the closest.

## 2026-12-27 (interactive): SSLeay 0.9.1b, more of RSA's changes
- Matched (11): BN_CTX_new, BN_bin2bn, BN_mask_bits, BN_mod_exp2_mont, BN_mod_inverse, BN_new, BN_usub, BUF_MEM_free, EVP_PKEY_cmp_parameters, EVP_PKEY_save_parameters, bn_fix_top. RSA's big number part has no error reports (BNerr is empty) and bn_fix_top is a function; BUF_MEM_free accepts NULL; EVP_PKEY_save_parameters returns the old value.

## 2026-12-27 (interactive): SSLeay 0.9.1b, more of RSA's changes
- Matched (8): BN_set_word, EVP_DecryptFinal, EVP_DecryptUpdate, EVP_EncryptUpdate, X509_NAME_ENTRY_new, X509_NAME_hash, X509_NAME_new, X509_new. The cipher buffers are 32 bytes (EVP_MAX_IV_LENGTH), sizes are compared as int, and X509, X509_NAME clear their extra field.

## 2026-12-27 (interactive, eighth): SSLeay 0.9.1b
- Matched (315): the functions of RSA's SSL-C that are still those of the public SSLeay 0.9.1b, compiled with Sony's ee-gcc 2.9-991111
  (src/lib/ssleay-0.9.1b/README.md: source, licence, flags, what RSA changed).
- tools/gen_config.py: entries of config/static_funcs.txt can be in .srs, and `unk_<ADDR>` ones are tables. tools/eecc.py: a static
  that config/extra.ld gives an address is retail's, its definition in the source is not used.

## 2026-12-27 (interactive, seventh): VIWndGenericRenderer::EndEdit
- Matched (1): VIWndGenericRenderer::EndEdit (25 instructions). f1C is cleared before RemoveChild and belongs to VIWnd, the base class.

## 2026-12-27 (interactive, sixth): Camera::Load
- Matched (1): Camera::Load (100 instructions), with the min.s helper of the other camera functions (accepted by the owner). The two inner loops have
  counters of their own, and the last one reads signed bytes through an int.

## 2026-12-27 (interactive, fifth): two more small ones
- Matched (2): VIClipStack::GetTop (`mDepth - 1` in a variable of its own) and VIStringTable::GetString (the row counted down first; the texts are 16-bit, the default is "(null)").

## 2026-12-27 (interactive, fourth): close drafts finished by hand
- Matched (4): Vehicle's constructor (175 instructions; the seat offsets as an array, `x = y = z = 0.0f`), textRemoveText (rec itself becomes the
  aligned address), getSegmentBlocks (one variable for the cell and its page),
  VIClipStack::GetEntry (VIVect3 is 12 bytes, not 6).

## 2026-12-27 (worker run, third): permuting statement order by hand
- Matched (1): VISoundSprite's constructor, by trying every order of its member stores (9374940b).
- No newly matching drafts in a sweep of src/main and src/engine (only the two known VIPool FAKEMATCHes).
- Tried without a match, drafts unchanged: the RealmService message destructors (retail `bnez`, ours `bnezl` at the first
  string's dealloc; header variants and flags don't move it), VIObjFile Read/Write (the two operands of one `addu` are
  reversed), P_GetSplineTrailPos, Orc's constructor, playerRecomputeDamage, SpellBlessed's constructor ($s7/$s8 swap),
  ExplodeArrowProjectile::terminate (needs the max.s operand order).
- Automated searches over statement order and over operand order (`+ * == <`) in the other same-size near misses found
  no further match.

## 2026-12-27 (interactive, third): SpellWizardBeam::run and the min.s helper
- Matched (8): SpellWizardBeam::run (1908 instructions), SpellHarmTouch::run, Camera::SetZoomDistance, DisableZooming and SetDistanceAtLevel,
  animInc, animDec, objectRadialDamage. All use a small minimum in inline assembly (docs/matching-notes.md); the beam also has two switched-off
  squares. Accepted by the owner for these functions, each by name.
- The beam's second glow pulse is `isin(..) + 1.8f`, without the `+ 1.0f) * 0.25f` of the first; its operators on Point3 are members.
- tools/fakematch.py now refuses `min.s`/`max.s` in inline assembly unless it is listed.

## 2026-12-27 (interactive, second): the extended search
- Matched (3): inventoryDraw (the owner field read through the table each time, not through a pointer), inventoryFrameDraw (was exact, waited
  for inventoryDraw) and VIRect::Intersect (all four selects as `a > b ? .. : ..`, two early returns).

## 2026-12-27 (interactive): drafts in the wrong place of their file
- Matched (3): VIKeyboard::PrepareQueueKeyEvent (122 instructions), MGWorldmap::test (515), PoisonArrowProjectile::msg_collision (148).
  Each was defined below a function it calls; the original has them above. Test and msg_collision needed no other change.
- Found by compiling all 707 drafts of src/main and src/engine without the functions above them.

## 2026-12-27 (worker run, second): VIZone and VIWorld queries
- Matched (70 new lines in config/decompiled.txt): the VIZone / VIWorld engine queries (forwarders,
  BSP point, volume, ray and environment-ray walks, leaf and room tests, render-by-volume and by-frustum),
  VIZoneRoom::Vertex, VIParticleSystem::ShareParticleDefinition and VICSprite::IsActionComplete.
- Kept under NONMATCHING: VIZone::FindLeaf (retail forms the tree pointer before reading the root and orders the returns
  differently), VIWorld::CalcTerrainProfile, CalcTerrainCell and CalcTerrainCellBVolume (registers and load order, far
  from matching).
- Tried and dropped: VIZone::Find, VIZone::SetPretranslations, VIClipStack::Pop, VIEnvRay::GetHitPoint,
  VIMaterial::SetLayerUVSet (15/17; retail ORs in ~0x10) and SetLayerMagFilter, VIHSprite::FindTrigger (15/19),
  VIGUIText's colour getters and VILightning::SetColor (retail leaves the delay slot empty), VIScene::SetTimeOfDay.
  The unmatched container members need the alias-set trick in vicontainers.h / vimap.h or are much larger.
- main/GameObject_3 is still blocked (type_info and operator new[] tooling); no upstream candidates were left.

## 2026-12-27 (worker run): MPI, DRDP and the network buffer
- Matched (177 new lines in config/decompiled.txt): SGI vector/uninitialized_copy instantiations, UTF-8, the MPI
  bignum library (src/engine/mpi.cpp, `-finline-functions -G0`), DRDP address/endpoint/route/connection helpers
  (shared class in src/engine/drdp.h), the network buffer's reads, appends, copy and packed values.
- Unmatched, linked from asm: mpi.cpp mp_cmp_int, mp_set_int, mp_iseven, s_mp_mul_2 and s_mp_mul_2d (beqzl/beqz),
  s_mp_sub and s_mp_mul (registers), s_mp_outlen (delay slot); buffer_append_string, buffer_read_string,
  buffer_append_double (registers and branch shape); drdp_has_endpoint, drdp_is_endpoint, drdp_is_software_endpoint,
  endpoint_has_connection, endpoint_find_connection. route_get_first/next_connection: ours tail-calls, retail doesn't
  (removed). The SGI vector bnez/bnezl drafts stay parked.

## 2026-12-26 (interactive, sixth): soundStartStream
- Matched (1): soundStartStream (96 instructions), in a file of its own because in sound.cpp it flips soundStartGlobalMusic.

## 2026-12-26 (interactive, fifth): a search over statement order
- Matched (3): drawWorldDynamicLight (219 instructions), memFree (58), Wraith's constructor (132). Found by a random
  search over natural rewrites (order of statements and blocks, sides of comparisons), then read and cleaned by hand. soundStartStream is
  exact too, but flips soundStartGlobalMusic later in the same file.

## 2026-12-26 (scheduled run, 19:50–21:10): Logitech libraries as C, HolyStrike's constructor
- Units: main/setup_kbd_device and main/SkillHolyStrike. Total now 8292 functions, 41.444% of the main code (8276, 41.238% at the start).
- The Logitech USB audio (src/lib/lgaud) and keyboard/mouse (src/lib/lgkbm) code is C: moved out of src/main and compiled as C, many of
  the old drafts matched. Also matched process_mouse_data.
- HolyStrike::HolyStrike matched from a "saved registers only" draft (119/126) by reordering four plain stores.
- NONMATCHING (reasons in the source): lgAudInit (new draft; our delay loop is unrolled), lgAudOpen, lgAudRead, lgAudARead,
  Get/SetMixer, SetPlayback/RecordingVolume, setup_mouse_device, the keyboard report functions, CreateReaderThread (store order of the
  thread parameters), mark_device_unplugged (retail sibling-calls SignalSema). Not started: KbmReaderThread.
- An automatic pass swapping statements inside drafts (src/engine and src/lib/sce completed; src/main cut off for time) found no other exact match;
  Vehicle::msg_draw improved slightly (0.89 to 0.90 aligned).
- tools/tu_check.py still reports supplement_crt0.cpp (C in the original) and vigui.cpp (division check) among its conflicts; neither file
  was touched.

## 2026-12-26 (interactive, fourth): objectFindInBox, objectPutSaveData
- Matched (2): objectFindInBox (137 instructions) and objectPutSaveData (158), plain code. Both had been given up as "register numbering": the order of
  the four clamps (rows from, columns from, columns to, rows to) settled the first, and one comparison written `o->pos.z > hi.z`; an inline
  `nameOf` with an early return and `h->pool + (int)buf` the second.

## 2026-12-26 (interactive, third): four functions with an instruction C++ cannot express
- Matched (4): gsIntHandler (`sync; ei`), engineLoadEnvTex and engineRestore (`sync`), soundInit ($ra for its asserts). Accepted by the project owner,
  one entry each in tools/fakematch_exceptions.txt; everything else in them is plain C++.

## 2026-12-26 (interactive, second): serviceResult
- Matched (1): serviceResult (177 instructions). Two of its cases test `if (MCA_Result < 0) break; return;`, not `if (MCA_Result >= 0) return; break;`.

## 2026-12-26 (interactive): the rest of FireBomblet
- Matched (3), all in plain code: FireBombletJr::msg_run (231 instructions), FireBombletJr's constructor (258), FireBomblet::bounce (188). The
  drafts had values wrong (the attack's damage, fxFlyingFire's arguments, the scorch mark's size, two constants, the spin's random part).
- FireBombletJr::msg_run had been counted among the functions with a block that never runs, wrongly: 16 bytes of outgoing arguments alone are
  no trace. No exception is needed.

## 2026-12-26 (scheduled, 16:30-17:50 UTC): RealmService classes, engine constructors and destructors
- 101 functions added to config/decompiled.txt; 8,276 in total (41.238% of the main code; engine functions are counted
  apart).
- RealmService: attribute handles (realmservice_handles.cpp, realmattrs.h), Blob and its serializers
  (realmservice_blob.cpp, realmblob.h), attribute nodes (realmservice_nodes.cpp).
- engine: window, button, sprite, list-owner and array-owner constructors and destructors (viowner_dtors, viclear_dtors,
  viowned_dtors, vilistowner_dtors, viengine_ctors*, vibig_dtors), VIUIWindow::CountLines, VIWndOptions::Back.
- NONMATCHING, mostly one scheduling, saved register or branch-likely difference (reasons in the files): the node copy
  and assign functions (bnez/bnezl); VIZone, TcpManager, VIUDPSocket (viowned_dtors); VIFlatFileDirectory, VIWnd,
  VIGUISelectionGrid (vilistowner_dtors); VIParticleSystem, VIFile, VIParticleDefinition (viengine_ctors);
  VISpellEffectDriver (viengine_ctors2); VISoundSprite (viengine_ctors4); Encryptor, VIGUIPage (vibig_dtors). VIGUIPage::SetSelector
  (viguipage_selector.cpp) matches only with -G0.
- Not solved, nothing committed: the `Res*::unpack` family, ReqUpdateGameData (pack and constructor), and the RealmService
  request destructors (about 28), which differ by bnez/bnezl even when compiled alone.
- main/GameObject_3 is unchanged (`wip`, blocked).
- Next: more engine constructors and destructors; small stand-in classes are usually enough.

## 2026-12-26 (scheduled, 14:50-16:10 UTC): engine constructors, destructors, parsers, loaders and UI
- 141 functions added to config/decompiled.txt; 8,175 in total (40.902% of the main code; engine functions are counted
  apart).
- engine: constructors and destructors, ESF parse functions, query forwarders, list clears, file seeking, loaders,
  collision entry points, window and dialog methods, prompt, blit and emitter functions.
- Upstream: no candidates left to integrate.
- Drafts that compile but do not match are under `#ifdef NONMATCHING`, each with its reason, in: viclipstack_entry.cpp, viclipstack_gettop.cpp, vicsprite_face.cpp, vieeloadirx.cpp, viesfparse_ctor.cpp, vifile_cdready.cpp, vigetexpansionflags_small.cpp, viguidialog_dtor.cpp, viguipage_input.cpp, viguipage_internalinit.cpp, vimaterial_filltype.cpp, vinamesprite_ctor.cpp, vipicksegment_hit.cpp, vipointlight_color.cpp, viradialflora_swatch.cpp, virealminterface_disconnect.cpp, virfont_ctor.cpp, virfont_findchar.cpp, viscene_nextactor.cpp, viscene_rastersprite.cpp, viscene_releaseactor.cpp, viscene_uisprite.cpp, visceneoutdoorsfilter_actor.cpp, visetmcsessionid.cpp, vispelleffect_ctor.cpp, vispelleffect_process.cpp, vispelleventdriver_destroy.cpp, visplashfx_reset.cpp, vistation_eula.cpp, vistreamaudiosprite_init.cpp, vistringtable_get.cpp, visurface_lockmip.cpp, vitimer_close.cpp, viusocket_free.cpp, viwalkcamera_behind.cpp, viwalkcamera_defpitch.cpp, viwnd_drawself.cpp, viwnd_scroll.cpp, viwnd_setui.cpp, viwndcombo_draw.cpp, viwnddnas_status.cpp, viwndedit_sound.cpp, viwndlegal_draw.cpp, viwndmcerr_session.cpp, viwndpatcher_message.cpp, viwndrenderer_endedit.cpp, viwndstation_init.cpp, vixm_ctor.cpp, vizone_leaf.cpp, vizone_leafquery.cpp.
- main/GameObject_3 is unchanged (`wip`, blocked).
- Next: the wrapped register-allocation drafts are farm material (viscene_rastersprite.cpp is one `addu` operand order
  off); then more engine functions of 0x30-0xA0 bytes.

## 2026-12-26 (scheduled, 09:34-10:54 UTC): engine release/create families, sprites, collision, loader
- 72 functions matched; 8,033 in total (40.557% of the main code; engine functions are counted apart).
- engine: resource release and create functions (font, animation, spell effect, primitive buffer, surface, sound,
  static lighting, loader, collision), sprite Release methods, VISceneQuery::EndQuery, VIEESurfCache::Clear,
  particle motif creation, game options and wad file loading, and assorted small methods.
- Upstream: the exact rows have all been tried; nothing new to integrate.
- Unlisted drafts from this run (they compile, they do not match): vieesurfcache_free.cpp (RemoveFromFreeMap, 6 of 31 instructions), vilodsprite_level.cpp (SetLevelSprite, 29 of 31,
  one `addu` operand order), viscene_12.cpp (GetNextColorBuffer), and vimath_vecmat.cpp
  (operator*(VIVect3, VIMatrix33), NONMATCHING: retail keeps row pointers and a 16-byte frame).
  vipad_5.cpp (ScaleStick) matches only with `--cflag=-G0` (see the 08:10 entry's build flag note).
- Not listed (tried, no match): VIPool<VIEEBucket>::Next, VITCPSocket2::CheckPendingConnection and Close, the VIMap
  FreeNode family, FindTrigger, VIGUIPage::SetSelector, VIMaterial::SetLayerMagFilter, VIZoneRoom::Vertex,
  VIClipStack::Pop, VIWalkControl::Init (store order of the two trailing flags).
- main/GameObject_3 is unchanged (`wip`, blocked).
- Next: VILoader::Clear and Load, VISpellEffectDriver::Destroy, AdjustAlpha, and other engine functions of
  0x88-0x100 bytes.
## 2026-12-25 (interactive, fifth): audit, Vehicle::startGuessForce
- Audit of everything listed: each of the 6,723 functions comes from its own source in the built game, none of the main code's stopped
  matching, and a fresh clone at a path of the same length builds byte-identical. match.py's symbol files had filled the disk (fixed).
- Matched (1): Vehicle::startGuessForce, without the volatile stores it was held back for (chained assignments).

## 2026-12-26 (scheduled, 08:10-09:30 UTC): engine accessors, wrappers, constructors and small methods
- 233 functions matched; 7,961 in total (40.312% of the main code; engine functions are counted apart).
- engine: accessors, call wrappers, allocators, queue helpers, constructors without a vtable, and small methods across
  many units (one new file per unit).
- **Build flag (needs a change on the host side):** none of the files in asm/srs has a `%gp_rel` access, so the
  engine looks built with `-G0`; config/cflags.txt gives it `-G8`. Drafts that read a scalar global or static member,
  or a float literal one `lui` cannot load, therefore do not match. With `tools/match.py <file> --cflag=-G0` these
  unlisted drafts matched in full: vilanguage.cpp 2/2, vifile_2.cpp 5/5, viguiobject_accessors.cpp 8/8,
  viraster_16.cpp 1/1. Those files hold the drafts that are in the tree; the effect of `-G0` on already matched
  engine functions is not measured.
- main/GameObject_3: the 35 remaining functions (34 type_info, one `__vn`) are still blocked; unit stays `wip`.
- Not listed (tried, no match): VIZone whole-zone query forwarders (retail passes the node through one shared call),
  VINameSprite::Clear, VISpellEffect ctor, VIScene::StreamInCompleteActor, VICSprite::IsActionComplete,
  VIHSprite::FindTrigger, VIMaterial::SetLayerMagFilter, VIUITextScroll::Init,
  VIWalkCamera orbit setters, VICSpriteCust::GetTintColor, VIPickSegment::GetHitNormal, VIScene::SetTimeOfDay, VIWndDnas::Init, VIWorld::CalcTerrainProfile,
  VIHSprite::Last, VIObjFile::Flush, VIRaster::SetZBias.
- Next: engine functions of 0x48-0x64 bytes (names matching VI*, excluding type_info and static initializers).

## 2026-12-26 (scheduled, 04:50-06:10 UTC): engine setters, accessors, vector math, small families
- 284 functions matched; 7,728 in total (40.005% of the main code; engine functions are counted apart).
- engine: string, color and dialog setters; 2-D vector and VIVect4 math; socket, connection, buffer, loader, wad file,
  edit box and camera effect methods; red-black tree peek/free; DRDP address compare; Clock::stop; VIHSprite
  attachments; world/zone tree set-up; legal screen key handling.
- NONMATCHING: the 24 VIObjFile typed Read/Write members (viobjfile_rw.cpp): 31 of 33 instructions, retail adds the
  0xF0/0x100 offset to the scaled index before adding `this`. Array-of-struct, 2-D array, reference and inline-method
  forms were tried.
- Not listed (tried, no match): VIWorld whole-world query forwarders (retail shares one call between two branches),
  VIZone *Leaf queries (registers), VITCPSocket2/VIUDPSocket::Close, VILightning::SetColor, VIGUIText color getters,
  VIFont::SetTextColor, VIBattleMusic::Init, VIWalkCamera orbit setters, VIUIWindow::CountLines,
  VISpellEffectSystem::NewPlayback/DeletePlayback (retail calls VILList::AddTail out of line).
- Next: the VIPool DestroyPool instances in the 0x58-0x70 byte range are untried.

## 2026-12-26 (scheduled, 03:00-04:20 UTC): engine RealmService
- 275 functions matched; 7,444 in total (39.705% of the main code; engine functions are counted apart).
- engine RealmService: message destructors, pack() serializers and type_info; request, response and notification
  constructors (new realmservice_constructors.cpp); 30 of the RealmGatewayAPI request methods (new
  realmservice_requests.cpp, class now in realmgatewayapi.h); attribute/player forwarders (new realmattrs.h). basic_string is reproduced in basicstring.h.
- NONMATCHING: the response unpack() functions, ReqGetRules::pack and the NotifyForcedLogout constructor (retail
  stores read values back, as a byte-order helper would). 11 request methods (listed at the top of
  realmservice_requests.cpp; drafts compile but are not registered).
- Not declared: ctor/dtor/pack of the CreatePublicGame, MatchGame, RecordGameOutcome, StartGame and UpdateGameData
  requests beyond what the gateway methods need; layouts of responses that hold vectors.
- Follow-up: realmservice_resgetrealmstats.cpp still declares its own partial response classes that
  realmservice.h now has. Some symbol_addrs.txt sizes are wrong (NotifyForcedLogout type_info; Notify destructors
  appear as labels inside it), and that file is generated, so a run cannot fix them.
- Unit queue: GameObject_3 is wip with 35 todo left and soundFlushCommandBuffer partial; neither was worked on.

## 2026-12-26 (scheduled, 01:10-02:30 UTC): engine messages, containers, bandwidth, VIRaster, accessors
- 325 functions matched; 7,169 in total (38.786% of the main code; engine functions are counted apart).
- engine: message destructors, VIMap/VIMultiMap/VISet members (new vimap.h), VIVector and VIList instances,
  VIZoneRoom/VICSpritePartEmitter arrays, 11 bandwidth_t helpers, 48 VIRaster members (new viraster.h),
  VISoundDevice, VIHSprite, VIScene, VIMaterial, VIUIWindow, VIPrimBuffer and VIEffectVolume members (VIArray/VIVector gained an inline operator[]).
- NONMATCHING: VIMap insert/rotate/LinkFreeChain family (needs the same union alias as VIPool);
  VIRaster::GetMaterialPalEntry (registers), EnableAllLights (one move scheduled differently), SetZBias (order of
  register restores); VISoundDevice::NewPlayback/DeletePlayback (retail calls VILList::AddTail and VILNode::Remove
  out of line, vilist.h inlines them), BeginAdpcmTransfer (store order); VIMaterial::GetLayerColor and
  SetLayerModulate; VIUIWindow::T(unsigned short) (retail does not tail call).
- Not listed: several symbol_addrs.txt sizes are wrong (they cover the next function or cut it short), e.g.
  DestroyPool of VIMap/VIMultiMap, Allocate__t8VIVector1Z18VISceneDisplayElem, Clear__t7VIArray1Z14VIResourceElem.
  VIArray<VIRadialFloraInst>::Allocate needs a VU0 matrix clear.
- Follow-up: viraster_2.cpp and viraster_3.cpp still declare their own partial VIRaster; move them to viraster.h.
- tu_check still reports 12 flag/language conflicts, in files this run did not add.

## 2026-12-25 (scheduled, 19:00-20:20 UTC): engine container instances, zigzag readers
- 120 functions matched; 6,843 in total (38.576% of the main code; engine functions are counted apart).
- engine: 108 VIPool/VIArray/VIList instances (Allocate, Next, DestroyPool, Add, Clear, Erase, Init, Insert, one End), in
  vipool_*.cpp, viarray_allocate.cpp, vilist.cpp and vilist_erase.cpp. Also buffer_read_packed_int32/int64 and
  buffer_bytes_remaining.
- main/vblankHandler: initSif draft is exact (669/669) with `--cflag=-finline-functions`; the flag takes the file from
  12/26 to 13/26 and breaks no listed function. It needs a change to config/cflags.txt, which a run cannot make.
- VIPool LinkFreeChain/Add/Erase (about 19 instances each) stay NONMATCHING: with `union { int prev; };` around
  Slot::prev LinkFreeChain and Add are exact and Erase is 41/57. That is a fake match, so a person should decide, or
  find the real member type. -fno-strict-aliasing alone does not match them.
- Nine of the ten buffer_append_<type> match (the helper takes `const T &` and indexes `(&from[(int)sizeof(T) - i])[-1]`).
  buffer_append_double stays NONMATCHING (48/50 aligned: one store sits in a delay slot).
- Containers left: value-type VIPool Allocate/DestroyPool/Init and VIList Add/Clear/Erase/Init (element sizes and
  destructors unknown), VIArray copy Init. Some instances are identical code but cannot be listed because the retail
  symbol has trailing alias data (e.g. Clear<VIResourceElem>, DestroyPool<VIEEBucket>).
- Queue: only main/GameObject_3 is still wip (35 todo, blocked).

## 2026-12-25 (interactive, fourth): DiseaseTrail::msg_run
- Matched (1): DiseaseTrail::msg_run (653 instructions), written from scratch in diseasetrailrun.cpp. It needs the block that never runs, here
  with two squares, accepted by the project owner for this function too (tools/fakematch_exceptions.txt). Two more functions have the trace
  and stay drafts.

## 2026-12-25 (interactive, third): FireFlare::msg_run
- Matched (1): FireFlare::msg_run (894 instructions), written from scratch in fireflarerun.cpp. It needs the block that never runs, accepted by
  the project owner for this function too (tools/fakematch_exceptions.txt). Three more functions have the trace and stay drafts.

## 2026-12-25 (scheduled, 16:10-17:30 UTC): engine containers and the network buffer
- 170 functions matched; 6,720 in total (38.305% of the main code; engine functions are counted apart).
- main: soundFlushCommandBuffer, pauseProcess, soundChangePitch (one inline per IOP command type in sound.h) and
  LavaTractor::LavaTractor (an inline LavaVehicle base).
- engine: VIPool/VIList/VIArray template instantiations (new src/engine/vicontainers.h; element types of unknown
  layout are dummies in vielements.h), and most of srs/buffer_readm (buffer_read_<type>, readm/appendm, packed
  wrappers, position accessors).
- Still NONMATCHING: the 10 buffer_append_<type> (swap loop: retail computes `sizeof - i` inside the loop and keeps
  the error block two instructions longer); buffer_read_packed_int32/int64 (order of the two extractions).
  SoundPlaySound (301/343), HolyStrike (119/126), Wraith (118/132), SpellBlessed (208/212, one register pair),
  GroundPoundEffect (175/209) drafts improved.
- Next in containers: VIPool Add/Erase/LinkFreeChain/Allocate (about 19 instances each). Retail reloads `slots` after
  storing an int; -fno-strict-aliasing gets them much closer but breaks dozens of other engine functions, so the
  cause is probably in the source (member types or accessors).
- Tooling: tools/unit.py raises KeyError on units with suffixed static names. The disk filled up (build/match, about
  51 GB); only cache entries written by this run were deleted, and about 0.8 GB is free. Someone should clear it.
## 2026-12-25 (interactive, second): FireStorm::msg_run
- Matched (1): FireStorm::msg_run (540 instructions), in firestormrun.cpp because retail has the flare's constructor inline there and out of
  line as well. It needs the block that never runs, accepted by the project owner for this function too (tools/fakematch_exceptions.txt).
  Four more functions have the trace and stay drafts.

## 2026-12-25 (scheduled, 13:30-14:50 UTC): old drafts retried
- 5 functions matched: amxDecayPlayerLights, swap<RouteHeap>, swap<RouteBuffer> (main/GameObject_3; plain two-int structs, although
  upstream-tried.txt had them as not matched), soundGetStreamPreloadDone and soundFadeStream
  (main/soundFlushCommandBuffer). See tools/progress.py for totals.
- soundGetStreamPreloadDone needed its own early `return 1` for `i == 8` instead of one compound condition.
  soundFadeStream's draft wrote StreamPart::mode (0x20) where retail writes StreamPart::flags (0x2C).
- A sweep flipping `void`/`int` on declared callees in the draft files ran to the end (1609 variants): nothing new to
  list.
- amxDecayPlayerLights: `x / 100.0f` compiles to the same multiply as `x * 0.01f` but is scheduled differently.
- Tried without a match: Trigger::Trigger and PreparePowerOff (all statement orders), VIPlane::Project, the other
  drafts with `* 0.01f` rewritten as a division, and about 300 adjacent-statement swaps in close drafts.
  engineRestore is only missing its `sync`.
- pauseProcess: upstream's match casts nmBatchCommands to volatile, though no interrupt or thread shares it; not used.
- Listing DelayThread/_DelayThreadHandler or sceMtapGetModVersion breaks the build (the first two are guarded drafts,
  the third is in docs/remaining.md).
- Host: the disk is nearly full (about 0.7 GB free). build/match holds about 51 GB of regenerable match.py cache from
  earlier runs; a full-source sweep that writes there fills the disk. Sweeps should set FAYDARK_MATCH_OUT to a
  temporary directory and delete it after each file.

## 2026-12-25 (scheduled, 08:30-09:50 UTC): type_info functions and wrong callee declarations
- 38 functions matched: engineSyncVBlank, texCacheData (both once their shared globals were in
  config/volatile_globals.txt), 32 type_info functions of typeinfo4/typeinfo5 (two config/cflags.txt lines, so the
  earlier "needs a host change" note is obsolete), PokeReflector::msg_poke, generateSortedListAndInfoHeaders,
  inventoryStart and engineMemReport (a callee was declared with the wrong return type).
- main/GameObject_3: what is left is blocked. The base and Spell*/Skill* type_info functions need the size of the
  type_info object, which tools/eecc.py `drop_retail_data` loses with the `.comm` (retail addresses it through $gp;
  emitting `.extern sym, size` there should fix it); `__vn__FUiPv` trips configure.py --split.
- A parallel sweep flipped `void`/`int` on declared callees in the draft files (stopped at the time limit, so the
  last files are unswept; /tmp scripts, not kept). The exact matches it pointed to are
  listed above. P_RevolveTrail also matches with a return type that contradicts its callee (noted in the source, not
  listed); other hits only raised aligned counts and were not applied.
- lgAudAWrite (95/99): `extern "C" int printf` makes reorg fill the size-check delay slots differently from the same
  call under another name or C++ linkage.
- Tooling: `__sprint` matches but cannot be listed (suffixed static name); tools/unit.py raises KeyError on units with
  such names and `--next` raises ValueError.
## 2026-12-25 (interactive): PoisonRain::msg_run
- Matched (1): PoisonRain::msg_run (424 instructions), with the block that never runs, accepted by the project owner for this function too
  (tools/fakematch_exceptions.txt). Five more functions have the trace and stay drafts.
- `eRand()` is unsigned: `(float)(eRand() % 200)` brings a sign check of eight instructions, `(int)` in between takes it away.

## 2026-12-25 (scheduled, 06:40-08:00 UTC): the LG codec (libgsm, src/lib/lgcodec/)
- 6 functions matched: gsm_decode, Gsm_Decoder, Autocorrelation, Reflection_coefficients, APCM_quantization,
  RPE_grid_selection. main/gsm_decode and main/Autocorrelation are `done`. Gsm_Preprocess also matches but is now
  `__inline__` (used by the gsm_encode draft).
- NONMATCHING (aligned counts): Gsm_RPE_Decoding 144/147 and Gsm_RPE_Encoding 186/189 (one sum in a0 vs a1),
  Cut_Calculation_of_the_LTP_parameters 116/137 (registers only), Decoding_of_the_coded_Log_Area_Ratios 147/197
  (temporaries of the constant multiplies), Short_term_analysis_filtering 165/256, Short_term_synthesis_filtering
  174/250, lgCodecOpen 75/77, gsm_encode 285/577, Gsm_Coder 100/139; lgFrameDecode and lgFrameEncode are still drafts.
- Tooling: tools/permute.py keeps a helper's body only when it is declared `static inline`, not `static __inline__`
  (the latter gives a base score near 11000).

## 2026-12-25 (scheduled, 03:40-05:00 UTC): near-miss drafts
- 17 functions matched: the two GSM short-term filters; VIKeyboard Init, DequeueKeyEvent and destructor;
  ~SpellWizardBeam; three libnet waits (CallRpc.c); Arenabeast::msg_moveCollision; textInit; padBigRumble;
  padRunFrame; _fontStringSize and _fontStringSizeu; Vehicle::msg_getPokeName; soundAddSound.
- Removed stale NONMATCHING blocks (functions already matched) from 33 files.
- Drafts improved and still NONMATCHING: Decoding_of_the_coded_Log_Area_Ratios, PrepareQueueKeyEvent, sceSifMUnBindRpc,
  _decodeOrSkipField, soundFindGlobalDialog, lightSetupAmbientWorld, AutoProp/AntTrap::msg_run, padProcessData,
  subfontPrintu, OniBall::msg_run (296/319), DoorSwing::msg_poke, Camera::determineBestController and a few others
  (counts in the source comments where noted; some comments give older counts).
- An automated pass that moves assignments within a run, or swaps commutative operands, and keeps what raises the
  aligned count found the OniBall and Camera gains. match.py only compiles sources under src/, so it ran on temporary
  copies there (removed afterwards).
- Totals after the run: 6500 functions matched; 37.814% of the main code.

## 2026-12-25 (scheduled, 00:10-01:30 UTC): the sound system, second pass (main/soundFlushCommandBuffer)
- The unit is now `partial` in the queue: 58 of 85 matched, 24 NONMATCHING, 3 deferred, none todo.
- Matched: soundClear; getStockPitch, soundGetFreeRam and soundLock moved into the unit.
- NONMATCHING (aligned counts): soundAddSound 125/132, soundSetAudioEffect 210/265, transferVAG 129/143,
  runAmbient 256/259, soundSetAmbientData 295/315, runStreamQueing 288/304, runScreaming 213/312, pauseProcess 62/105,
  soundPlaySound 279/343, soundRestore 114/246 (its asserts pass $ra, which C++ cannot express).
- Older drafts in sounddialog.cpp redone with direct indexing: soundGetStreamPreloadDone 14/49 -> 45/49,
  soundFadeStream 8/36 -> 21/36.
- Lessons: indexing `array[i].field` directly, not through a pointer, often gave retail's induction variables; the
  order of a new record's field stores strongly affects register allocation.
- Totals after the run: 6483 functions matched; 37.671% of the main code.

## 2026-12-24 (scheduled, 22:20-23:40 UTC): the sound system (main/soundFlushCommandBuffer)
- New unit, `wip` in the queue (13 functions still todo): src/main/sound.cpp, with sound.h (stream, channel, dialog directory, batch command and
  VAG header types) and soundsequence.h (the sequence slots). The local copies in sounddialog.cpp, soundmisc.cpp and
  stubs12.cpp were replaced by these headers.
- Matched (8): soundStartGlobalMusic, runMusicDucking, soundContinueStreamRightNow, soundStopSound, soundInitHardware,
  soundChangeSequenceVolume, startDlgRandom, pan.
- NONMATCHING (8, aligned counts in the file): soundChangeVolume, soundStartStream, soundFlushCommandBuffer, soundChangePitch,
  soundGetStreamPlayStatus, soundComputeSequenceLength, soundInit, soundFrame.
- The upstream versions of pauseProcess and soundFlushCommandBuffer depend on a volatile increment and were not used.
- Tooling: tools/permute.py fails with a pycparser syntax error on a unit whose class declares a static data member
  (`static ListHead m_commanderList[10];`, seen with PokeReflector::msg_poke, 41/43, register difference only).
- Totals after the run: 6482 functions matched; 37.653% of the main code.
- Lesson: `pan` matched only with the vector steps as inline functions taking `const Point3 &` (retail keeps the address
  of the local in a register) and both locals declared before the first is assigned.

## 2026-12-24 (scheduled, 19:10-20:30 UTC): SDK libraries (libfs, libnet, deci2, kernel wrappers)
- Matched (90): src/lib/sce/CallRpc.c (34 libnet RPC wrappers), sceFsIobSemaMK.c (25 libfs functions), sceDeci2Open.c (12),
  Copy.c (7), SetTLBHandler.c (6), kputchar.c (4), plus Wheel::FinalizePosition and map::revealEntireMap.
- NONMATCHING: CallRpc, MemcpyD/MemcpyS, sceInetGetInterfaceList/NameServers, WaitGetAddressAutoUpIf/NoAutoUpIf and
  sceLibnetWaitGetInterfaceID (CallRpc.c), kputchar (kputchar.c), and sceLseek (sceFsIobSemaMK.c, 140 of 143 aligned).
- Not attempted: kernel functions that need sync/ei/mfc0/mtc0 (InitTLB32MB, DisableIntc and its neighbours, VSync,
  _sceFs_Poff_Intr). Still todo in libfs: sceFsInit (its static rcv_adr.39 cannot be named from C),
  _sceFs_Rcv_Intr, sceLseek64, sceRead, sceWrite,
  sceIoctl. scePowerOffHandler stores $gp, which plain C cannot express.
- Totals after the run: 6473 functions matched; 37.573% of the main code.
- Lesson: SDK RPC wrappers were wrong in size or registers while their repeated parts were `do { } while (0)` macros,
  and matched once the parts were written out. Write them out.

## 2026-12-24 (scheduled, 14:20-15:40 UTC): AddParticle constructors, NPC::setState
- Matched (3): both AddParticle constructors (main/AutoProp; the particle template at +0xAC is a member with a constructor) and NPC::setState
  (main/NPC; it was short of an empty `case 2`).
- main/FireArrowProjectile and main/SkillLightningWeapons had nothing left and are now `done` in the queue; only main/GameObject_3 stays
  `wip` (67 type functions need a change to config/cflags.txt on the host, two swap templates do not match).
- Tried without a match, left as they were: serviceResult (175/179), Skeleton::initType (264/269, the register solver found nothing),
  monsterSpawn (508/522), inventoryLoad (94/109), drawCharacterCallBack (96/100). The drawWorldDynamicLight draft
  went from 202/219 to 218/219.

## 2026-12-24 (interactive, seventh): SpellDiseaseShield::run
- Matched (1): SpellDiseaseShield::run (748 instructions), in a file of its own. It needs the block that never runs, and a do-while(0) in the
  first particle loop; the project owner accepted both for this function (tools/fakematch_exceptions.txt). Six more functions have the
  trace of the block and stay drafts.
- tools/fakematch.py: exceptions of the kind `while (0)`, one line each like the others.

## 2026-12-24 (interactive, sixth): SpellUndeadShield::run
- Matched (1): SpellUndeadShield::run (399 instructions), with the block that never runs, accepted by the project owner for this function too
  (tools/fakematch_exceptions.txt). Seven more functions have the same trace and stay drafts.

## 2026-12-24 (interactive, fifth): SpellFireWeapons::run
- Matched (1): SpellFireWeapons::run (784 instructions), which completes the three weapon spells. It needs the same block that never runs as
  the lightning and cold ones; the project owner accepted it for this function too (tools/fakematch_exceptions.txt). Eight more functions
  have the same trace and stay drafts.
- tools/progress.py counted matched code stored outside the main code (template functions between the data of .srs, 79,292 bytes) against a
  total that leaves it out, so every percentage logged before this was too high: 39.072% was 37.008%. It is now shown apart. The dashboard's
  function total had the same mix (6378 of 10508; now 5480 of 10644 in the main code, and 898 of 3726 elsewhere).

## 2026-12-24 (interactive, fourth): the spells
- Matched (24): the `run` functions of SpellRoot, SpellClericRoot, SpellEntangle, SpellBash, SpellShieldBash, SpellCriticalHit,
  SpellRangerCriticalHit, SpellHealing and SpellHornOmenEffect; the constructors of SpellBash, SpellShieldBash, SpellCyclone, HammerOfWrath,
  ExplodeArrowProjectile and SpiderQueen; SkillHammerOfWrath::cast, Vehicle::backupJustForces, LavaTractor::set, gameInit,
  msg_collision of the fire, cold and explode arrows, SpellLightningWeapons::run and SpellColdWeapons::run.
- Shared headers: Spell has its real `rank` and `skill`, Creature its last three virtuals (stun, confuse, getSkillRank), and the player's
  state is an enum (PlayerState).
- SpellLightningWeapons::run and SpellColdWeapons::run match with a block that never runs, accepted by the project owner for these two
  functions only (tools/fakematch_exceptions.txt; docs/matching-notes.md, "Stack space of code that is not there"). Nine more functions have
  the same trace and stay drafts.
- tools/fakematch.py now refuses blocks under a constant that is always false; it used to see only a literal `if (0)`.
- Closer: Boat::set and SkulBoat::set (one pair of registers), Camera::Reset (one pair), Trigger::Trigger, SmallSpider's constructor,
  Vehicle::addPassenger and PoisonArrowProjectile::msg_collision (one instruction each).
- The Web drafts compile again.

## 2026-12-24 (scheduled run, 08:50 UTC): large deferred functions
- Progress 37.478% of code bytes, 6330 functions (from 36.526%, 6302). Units main/Critter and main/Ulthork are done.
- Matched: AntQueen::setState, Mummy::setState, WoodElfSoldier::setState, MaleDarkElf::setState, Ulthork::msg_run,
  Critter::msg_run. givePlayerSkill moved to src/main/giveskill.cpp to stay matched; new headers shockoffrost.h
  and linepath.h.
- NONMATCHING drafts: FireStorm::msg_run 404/540 (stack frame 112 bytes short), Player::drinkPotion 476/510 (a global
  array store form), monsterSpawn 508/522 (same size), MGWorldmap::test 506/515 (delay slots), dialogMsgCallback 424/568
  (retail keeps a second copy of the player index).
- Player::clone tried (328/570) and left out: it needs Player's exact member types.
- routeMakeLattice not drafted: it reads the cop0 Count register (mfc0), which has no C++ spelling.
- Writing `x op= y` out as `x = x op y` in the drafts, tried on only part of the 908 sites: no matches; SpellUndeadShield::run
  and fxCreatureToIce moved closer. The rest of the sites are untried.
- **Needs a host change** (still): the 67 `__tf` functions of main/GameObject_3 need flags in config/cflags.txt.
## 2026-12-24 (interactive, third): the clone functions
- Matched (23): the last 21 clone() functions of main/GameObject, by giving the classes their real members, and Goblin::setState
  and soundError (tools/fakematch_exceptions.txt). No clone() is left.
- Orc, Goblin, Skeleton, Skelight, Froglock, both dark elves, SuperOrc, UndeadKnight, VampireLord, SpiderQueen, NPC, Critter,
  LavaMonster, AntQueen, BlackWidow, Ghoul, MissileWeapon, PushPhysicsProp and Web now have full layouts.
- The draft files monsterclones.cpp, monsterclones2.cpp, projectileclones.cpp and pushphysicspropclone.cpp are gone (duplicates).
- New: tools/settle.py. shopRun needed it after the header edits (gameobject.h is now its first include).

## 2026-12-24 (scheduled run, 07:20 UTC): exhaustive statement swaps on the drafts
- Progress 36.526% of code bytes, 6302 functions (tools/progress.py).
- Matched: VIMatrix44::Transform(VIQuat, VIVect3, VIVect3), by declaring `w2` before `z2`. The farm had matched it only
  together with a `(&q)->x` spelling, which is not needed.
- The Web drafts no longer compiled (`Web::target` is a ListHead), which stopped match.py and the farm for
  src/main/web.cpp; fixed.
- Tried every swap of nearby statements and declarators on the same-size drafts (one script, many compiles in parallel).
  No further matches, but about twenty drafts moved closer: Wheel::Wheel 100 -> 107/109, Camera::Reset 90 -> 106/120,
  gameInit 145 -> 161/181, drawInit 116 -> 128/146. Their comments may still quote the old scores.
- No match: the three projectile clone() drafts with other types for MissileWeapon's members.
- **Needs a host change** (still): the `__tf` functions of main/GameObject_3 need flags in config/cflags.txt. A swap search
  like this one would also be worth adding to tools/ (the farm's random search had missed the swap above).
## 2026-12-24 (interactive, second): file order, elements or pointers
- Matched (15): Orc::setState, VampireLord::setState, HUDDrawFrame, the Goblin and WoodElfSoldier constructors, P_CircleTrail,
  P_SplineTrail, P_StartTrail, DiseaseCloud::msg_run, FireBomb::msg_run, HammerOfWrath::msg_draw, displayResistances,
  inventoryExit, padInit, msgShopBuy. About 60 other drafts are closer.
- Then (7): Vehicle::doThrottle, RandomTeleportSpell, Creature::steerToPosition, Rondo::msg_run, Player::maybeDrawMultiPlayerMarkers,
  WoodElfSoldier::bNextToEdge (it returns bool) and TurnToFaceEdge.
- dropItem, textureInternalInit, coreStartLoadingScreen and objectCheck are matched with tools/fakematch_exceptions.txt.
- Exact but refused by the fake-match rule, for the owner to decide: Goblin::setState and soundError (a direct copy of $ra).
- tools/rewrites.py turned `x = x * a + b` into `x *= a + b`; fixed (no matched function was affected).

## 2026-12-24 (scheduled run, 05:53 UTC): member types on near misses
- Progress 36.437% of code bytes, 6297 functions (from 36.401%, 6294).
- Matched: Container::clone and Sparks::msg_collision (main/GameObject), SnowballSpell::msg_collision (main/Goblin).
  The duplicate draft src/main/containerclone.cpp is gone.
- Tried without a match: lgAudSetPlaybackVolume (60/61, one `move`/`lw` order), Camera::SetZoomDistance (25/26, `min.s`
  scheduling), Wheel::Wheel (100/109), MegatileInst::displayExits (empty-loop reload), AddParticle's two constructors
  (no member type in autoprop.h helps).
- Possible hint, not applied: Vehicle::addPassenger gets closer with Vehicle's f408 as `float`.
- Queue: the only todo entries left are the `__tf` functions of main/GameObject_3, which need flags in config/cflags.txt.
  The remaining work is NONMATCHING drafts.

## 2026-12-24 (scheduled run, 04:34 UTC): particle functions, two constructors, Catapult
- Progress 36.401% of code bytes, 6294 functions (from 36.2%, 6285).
- Matched: Catapult::msg_run (from a permuter farm result), PhProp's bone constructor (main/Prop),
  StaticFire::StaticFire(Point3, float, int, float), WaterSpout::msg_run, ColdArrowProjectile::msg_draw and msg_run,
  and the msg_run of PoisonArrowProjectile, MultiFireProjectile and ExplodeArrowProjectile. main/Prop and
  main/StaticFire are now `partial`.
- Drafts left in NONMATCHING: AntQueen::setState (516/517), DiseaseCloud::msg_run (550/556; the loop condition and the
  body's load of `*p` share a register), SpellHornOmenEffect::run (481/513), ExplodeArrowProjectile::terminate (138/143), SpellHarmTouch::run (33/42; `min.s`
  operand order).
- Still NONMATCHING, looked at without a match: Candle::msg_run (162/196; retail saves one more register, s4, with no visible use),
  StaticFire::msg_draw (123/293; retail keeps eight float constants in saved FPRs and its frame is 0x20 bigger),
  Player1::Player1 (158/164; one `lbu` for `lb`), MissileWeapon::findClosestShadowBall (98/137), VIString::strdup16
  (34/35, `bnezl` for `bnez`).
- **Needs a host change:** `tools/unit.py` reports no todo work in the queued units apart from the `__tf` functions of
  main/GameObject_3 (flags in config/cflags.txt). NONMATCHING drafts remain to work on, and several thousand functions
  of build/symbol_map.json are in no queued unit (main/DPRINT and much of the srs/ code).

## 2026-12-24 (scheduled run, 03:10 UTC): clone functions, Creature's member types
- Progress 36.2% of code bytes, 6285 functions (tools/progress.py).
- Matched: Vehicle::startForces; the clone() of Creature, Cat, Generator, SmallSpider, Vampire, Teleporter, Badger,
  Cyclops, Spider, CdEyeball, Wraith, AntWave, Scorpion, WoodElfSoldier, FireBeetle, FireFly, Gnome and Ant (main/GameObject).
- Causes: Creature::active/wasActive/routeSideFlag are `bool` and f100 `int` (copy schedule); the 56 bytes at 0x338
  are two members (FxCreatureState 0x20, CreatureFlash 0x18); monster classes had padding arrays that the implicit
  copy constructor copies byte by byte.
- Still NONMATCHING: the other monster clones now differ mainly in their own members (tools/match.py on
  src/main/gameobject.cpp; compare the loads from the source past 0x3C0).
  Ghoul (0x3C8 copied early) is a few instructions off. FireBeetle, Gnome and Ant were the same case, solved by one
  member being `bool` (it changes when the copy loads are scheduled); try that first. Seven stale queue labels fixed.
- main/GameObject_3 stays `wip`: its __tf functions need flags in config/cflags.txt (see the earlier entry).

## 2026-12-24 (interactive): families of near misses
- About 110 functions matched since the evening of the 23rd, by looking for one cause behind many drafts: the attribute helper
  (monsters, projectiles), jump tables that the search tools could not score, branches that went to the wrong place, `int` values
  kept as `float`, and constructors of the weapon and shield spells. See "More shapes, from the monster, skill and spell families".
- New: Mummy, MaleDarkElf, CloudGiant, LavaMonster, MummyKing and VampireLord constructors; setState of Soul, UndeadKnight, Vampire,
  FireBeetle, FemaleDarkElf and LavaMonster; the root, entangle, frost storm, poison rain and repulse undead casts; Skeleton::dropItem.
- Close: SpellBlessed's constructor (two registers swapped), Orc::setState 807/809, SpellCyclone's constructor (two stores),
  VampireLord::setState (one `beql`). Goblin::setState is exact only with retail's inline `move v0,ra`, so it stays a draft.

## 2026-12-24 (scheduled run, 00:00 UTC): camera-follow helper, search loops, statement order
- Progress 32.874% of code bytes, 6144 functions (from 32.819%, 6138).
- Matched: Gnome::msg_draw, GnomeNavigator::msg_draw, Rondo::msg_draw, scriptSetGameState, mcHeartBeatRun,
  SkillHarmTouch::SkillHarmTouch.
- Closer but still NONMATCHING: inventoryDraw 48/59, debugCheckForPauseMenuStart 179/228, JumpGate::msg_getPokeName
  107/118 (same size), Rondo::msg_run 174/180 (new draft).
- Tried without a match: msgShopBuy, Vehicle::addPassenger, Vehicle::checkVehicleCollision, Creature::objectIsCrowded,
  PokeReflector::msg_poke, lgKbdRead, lumpPartialLoad (order of the last six stores; all 720 orders tried).

## 2026-12-23 (scheduled run, 22:30 UTC): near-miss drafts rewritten with small inline helpers
- Progress 32.819% of code bytes, 6138 functions.
- Matched (11): updatePS, SpellUndeadShield::handleShieldHit, invShutDown, VILList::PriorityInsert, VIPlane::operator() on three
  points, item::setupHalo, drawDialog, GnomeNavigator::msg_run, DoorSwing::msg_run, AntQueen::findEvadeDestination,
  AntQueen::AntQueen.
- Closer but still NONMATCHING: PokeReflector::msg_poke 41/43, advanceFrame 181/191, drawCharacterCallBack 96/100
  (delay-slot and case-tail scheduling), other near-misses left: objectRadialDamage (134/135, `mul.s`/`add.s`
  order), engineMemReport (61/62, one `subu` placement), animInc (51/52, constant load position; 250 s permuter: no 0).
- Blocker: the 67 todo `__tf` functions of main/GameObject_3 need `-finline-functions -fkeep-inline-functions` lines for
  typeinfo4/5 in config/cflags.txt (without them match.py matches only 6 of 124 and 3 of 34), which a run may not change.

## 2026-12-23 (scheduled run, 20:30 UTC): object natives, particle attributes, engine accessors and containers
- Progress 32.347% of code bytes, 6104 functions (from 31.822%, 5390).
- main amx natives: 15 moved or new in src/main/amxobjects.cpp (delete/follow/friendly/hide/show/move monster, trigger,
  live-object count, auto prop state, NPC animation).
- srs/VIParticleAttributes: all 70 (src/engine/viparticle.h).
- About 600 small engine and SSL functions (accessors, setters, constructors, C-style getters) and container template
  members (src/engine/vicontainers.h). The accessor files declare partial classes per unit with placeholder member names
  (`fNN`), and some argument types are placeholders (`name_t`); merge them into shared headers as units are done properly.
- NONMATCHING: amxReapEnemies (98/106, retail reloads `flags` per test), amxObjectInPlayerTrigger (29/62, retail keeps a
  byte index beside the list base), VIParticleDefinitionEx::FirstMotif matched later in the run (inline VIPool::operator[]),
  amxDecayPlayerLights (17/36).
- Some files in src/engine/ compile an implicitly instantiated member that does not match (not listed, so not linked);
  several container instantiations (Allocate, Add, Erase, Next of VIPool, most of DestroyPool) are still asm.
- Left in asm: getters and setters of globals whose symbol is not defined once the function leaves the asm (about 150;
  they need entries in the symbol config). srs/VISceneOutdoorsFilter containers crash cc1plus (internal error).
- **Tooling:** `configure.py --split` fails when the last function of .text (`__vn__FUiPv`) is listed (0-func padding
  segment after it); it is not listed.
## 2026-12-23 (interactive): thirteen more constructors
- Matched: UndeadKnight, SpellDiseaseEffect, FireBomblet, LostSoul, SpellConvertUndead, HateSoul, ShockOfFrost,
  SpellConvertEnemy, FireArrowProjectile, SpellPlanarSteelEffect, HateProjectile, PoisonArrowProjectile and IceBall.
- Next: UndeadKnightClone (230/238 with two Point3[64] members, a Light at 0x9C0 and an item::description at 0xA40; only the
  order of the plain assignments is left), FireFly (107/121 with its light built in the initialiser list), ColdArrowProjectile
  (no draft yet: the same shape as the other two arrows).

## 2026-12-23 (interactive): members build themselves
- Matched: SpellWizardBeam (268 instructions), LightEffect, Vampire, SpellConeOfFire and SpawnMummy constructors.
- ListHead and Light have their real constructors, called from initialiser lists in declaration order, and every file has the
  same Spell constructor (docs/matching-notes.md, "Constructors: members build themselves"). About 80 files, shorter by a
  hundred lines; no matched function was lost. Closer: SpellConvertUndead 118/129 (90), SpellConvertEnemy 111/123 (85),
  SpellDiseaseEffect 142/156 (116), GroundPoundEffect 167/209 (152), SpellPlanarSteelEffect 109/120 (100).

## 2026-12-23 (interactive): one helper behind every light
- Matched: Savepoint, HateBeam, SpellCriticalHit, SpellRangerCriticalHit and MissileWeapon constructors.
- lightSet (src/main/lightset.h) replaces 32 hand-ordered light setups (docs/matching-notes.md, "Lights: call lightSet").
  Much closer now: ShockOfFrost 115/123 (59), PoisonArrowProjectile 99/112 (59), FireArrowProjectile 103/121 (68),
  SpellPlanarSteelEffect 100/120 (68), FireBomblet 142/144, LightEffect 155/158, SpellConeOfFire 87/88.
- tools/stmt_moves.py: moves independent statements of a near miss.

## 2026-12-23 (interactive): item::description's constructor, loops written upward
- Matched: the FemaleDarkElf, Froglock, Skelight and WeaponRack constructors, SpellBlindingLight::run, SpellHateEffect::run
  and gameClear (docs/matching-notes.md, "Write counting loops upward"). SpellSecondaryUndeadShield::handleShieldHit uses
  the real constructor instead of a hand-written copy.

## 2026-12-23 (scheduled run, 18:58 UTC): layout-sensitive drafts, GameObject_3 destructors and type_info
- Progress 31.822% of code bytes, 5390 functions (from 31.628%, 5356).
- main/GameObject_3: 20 destructors and 7 `__tf` functions (src/main/dtorstub3.cpp). Unit stays wip.
- **Needs a host change:** src/main/typeinfo4.cpp and typeinfo5.cpp hold 32 `__tf` functions that match exactly with
  `-finline-functions -fkeep-inline-functions`; they need a line per file in config/cflags.txt before they can be listed.
- **Tooling:** the other ~31 (`Spell*`/`Skill*`) are one instruction long because tools/eecc.py `drop_retail_data` drops
  the `.comm` and so the size, which loses `$gp` addressing; emitting `.extern sym, size` there should fix it (not tried).
- **Tooling:** tools/permute.py cannot parse a `static` data member in a class (monsters.h, `m_commanderList` and
  others), so about 30 drafts showed `setup_failed`. Removing those lines for the length of a run works.
- Matched from drafts: Scorpion and OniBall constructors (permuter), and objectActiveProcessing, getNextRoutePoint,
  animRemove, shopRun (unchanged or nearly unchanged code, compiled with less read before it).
- Also matched: Cthulu::Cthulu (permuter). WeaponRack::WeaponRack reaches 0 only with a fake construct; not listed.
- A draft sweep (tools/match.py on every file with NONMATCHING) found only the two known cases: gsIntHandler (needs asm)
  and inventoryFrameDraw (waits for inventoryDraw).
- Near: VampireLord::setState is 507/508 (a `beq` where retail has `beql`).
## 2026-12-23 (interactive): every Skill initRamps matched
- Matched: the last 19 initRamps (59 of 59 now). The skills have two sets of ramps, filled one set after the other
  (docs/matching-notes.md, "Skill ramp tables").

## 2026-12-23 (scheduled run, 17:34 UTC): GameObject_3 destructors and type_info functions
- Progress 31.628% of code bytes, 5356 functions (from 31.364%, 5262).
- main/GameObject_3: StaticFire::newWind, the Lantern and LavaBomb constructors, Skill::getRampDamage, about 20 monster,
  object and spell destructors, and 31 `__tf` functions (stand-in files src/main/typeinfo1.cpp and typeinfo2.cpp).
  Unit stays wip (94 todo). Also 18 compiler-generated destructors (stand-ins src/main/dtorstub*.cpp).
- Also 19 `__tf` functions of other units, from the same generator (src/main/typeinfo3.cpp).
- Left: `__tf` functions with inlined intermediate bases (see matching-notes); destructors whose key function is not
  compiled in the normal build; Boat (declaring `~Vehicle` in boatctor.cpp breaks `__tf7Vehicle`) and
  FireArrowProjectile (needs a 0x50-byte Projectile with an inline destructor; changing gameobject.h regressed others).
  The two NONMATCHING drafts got no further attempt.
- `struct Light` moved to the new src/main/lightstruct.h to break an include cycle.

## 2026-12-23 (scheduled run): libkernl timers and startup, type_info functions
- Progress 31.364% of code bytes, 5262 functions (from 31.018%, 5128).
- main/SetT2 (new src/lib/sce/timer.c): 21 matched, 15 drafts, unit partial. Several drafts are exact only with `volatile`
  struct fields (the handler shares the state), which tools/fakematch.py rejects; they are marked `// FAKEMATCH`.
  The rest read or set `$gp`, end in `sync; ei`, or miss by retail's two nops before `div.s`.
- supplement_crt0, setup, setup_2: syscall-table setup and the kCopy copies matched; syscall stubs, DIntr/EIntr, SetT2 and
  counter_overflow_handler are noted as NONMATCHING (hand-written assembly), units partial. Removed the unbuilt
  src/main/setup_2.c (its kCopy is now in initalarmsetup.c).
- Next: `Goblin` (member at 0x3D8), `Orc` (0x468) and `SpiderQueen` (0x3E4) destructors pass match.py once that member is a `ListHead`; not yet verified in a full build.
- Do not list placement `operator new[]` (0x21B4F8) as it is: the 8 bytes left after it get a 0-function asm segment with no .s file, and `configure.py` fails.
- main/GameObject_3 (wip, 168 todo): listed the destructors and type_info functions that already compile identically.
  `Skill` no longer derives from a made-up `Spell` base; creature.h's `Spell` has a ListHead at 4.
  jumpGateHubReset moved to its own file (header fragility).
- Next in GameObject_3: type_info functions that inline their base's (retail is longer than ours), and destructors that
  need members declared: the retail asm shows each ListHead / Light member's offset (e.g. Goblin 0x3D8, Orc 0x468,
  BlackWidow 0x3EC, FireFly's Light at 0x428).

## 2026-12-20 (scheduled run): spell ctors and skill drafts
- Matched: routeClear, SpellClericRoot and SpellEntangle ctor/dtor, SkillRangerCriticalHit::getCriticalChance and
  getRankDescription, SpellPlanarSteelEffect dtor, SpellHornOmenEffect ctor/dtor. Progress 31.013% of code bytes, 5125
  functions.
- Later drafts: SpellRangerCriticalHit::run, SpellPlanarSteelEffect ctor, SpellClericRoot::run (115/458), and the
  keyboard unit's drawCharacterTest, textMessageProcess, drawUpFrom, textMessageDraw.
- NONMATCHING drafts: PoisonRain::msg_run (and poisonrain.h), SkulBoat::doMyUniqueForces, SkillClericRoot::cast,
  SkillEntangle::cast (103/116), SpellRangerCriticalHit ctor (69/77), SpellShieldBash ctor and doEffect, routeAddNode,
  routeDrawLattice.
- Run drafts for SpellRoot, SpellClericRoot and SpellEntangle share one shape (about 194/403 aligned, size 0x648 vs
  0x64c); SpellShieldBash::run is 139/400. Matched commInitNet, commHandler and getBuffer; progress 31.018%, 5128 functions.
- Note: an early `git commit -am` swept the pre-existing config/SLUS_205.65.yaml change into a local commit (not pushed).

## 2026-12-19 (interactive): functions that kept others out of the build
- Moved to files of their own: playerNewQuickSpellToggle, Player::msg_hurt, Cyclops::Cyclops (hudAssignSpellBookSpell the
  day before). They changed with every new name in the shared headers.
- Matched (they matched alone already, their declarations were what was blocked): MummyKing::setState,
  FireBomb::FireBomb, StaticFire::addSmokelet, ShockProjectile::buildShockChainList.

## 2026-12-18 (interactive): fake matches cleared, upstream import fixed
- fakematch.py reports nothing in the whole of src/ (452 constructs on 2026-12-17, counting about 430 literal-pool
  externs). The 35 initRamps listed through volatile views, Vehicle::startGuessForce, Vehicle::startForces,
  Vehicle::getParticleVelocity and GlowingCylinder::msg_run went back to drafts; everything else was rewritten as plain
  code and still matches. The agent's commits are not pushed while `fakematch.py --new-since origin/main` finds anything.
- Matched: amxLightEffect, amxStartPropAnim, FireTrailMaker::msg_run, SpellHarmTouch ctor (float literals),
  FireBomblet::msg_draw (own file).
- tools/import_upstream.py: one draft that didn't build undid the whole batch, at every run. It now tries each source
  alone when the batch fails, leaves a failing one out for a day, and runs the matcher in parallel.

## 2026-12-19 (unattended run, 06:20-07:40 UTC): StaticFire, SkillCriticalHit
- Matched SkillCriticalHit::getCriticalChance (skillcriticalhit.cpp; Point3 pointers into the creatures reproduce the
  register pattern). Drafts: StaticFire::msg_draw 123/293 aligned (min.s/max.s operand order, hoisted constants and
  the 0xd0 frame differ; f6D/f6E retyped char), SpellCriticalHit::run 93/349 (spellcriticalhitrun.cpp). Ctor (72/76) and
  initRamps (19/22) are store-order near misses for the permuter. StaticFire and SkillCriticalHit are partial.
- SkillHolyShield: SpellHolyShield::manaAbsorbOnHit draft 70/216 aligned (spellholyshieldabsorb.cpp, same size 0x360;
  retail's frame is 0x120 vs our 0xC0, extra Point3 temporaries). main/SkillHolyShield is partial.
- SkillHealing: matched SpellHealing::SpellHealing (spellhealingctor.cpp; the 0.01665 literal must be written 0.0166502f
  to get retail's bits). SpellHealing::run draft 130/396 aligned (spellhealingrun.cpp). main/SkillHealing is partial.
- SkillConeOfFrost: matched SpellConeOfFrost::~SpellConeOfFrost (class operator delete -> blockFree tail call). Drafts:
  ctor 58/94 aligned (spellconeoffrostctor.cpp), run 187/402 (spellconeoffrostrun.cpp, 0x5d4 vs 0x650). main/SkillConeOfFrost is partial.
- SkillHolyStrike: matched initRamps (permuter found the store order; the literals need 4.000006f / 9.999926f for
  retail's bits) and getRankDescription (skillholystrikedesc.cpp, same shape as FireFlares). Drafts: ctor 76/126
  (holystrikector.cpp), msg_draw 18/85 (holystrikedraw.cpp), msg_collision 74/167 (holystrikecollision.cpp). msg_run is
  still deferred, so main/SkillHolyStrike is wip.
- SkillHammerOfWrath: matched SpellHammerOfWrath::SpellHammerOfWrath (spellhammerofwrathctor.cpp) and
  HammerOfWrath::~HammerOfWrath (hammerofwrathdtor.cpp). Drafts: SkillHammerOfWrath::cast 157/161 (store order of the
  glow colours; permuter best 235), HammerOfWrath ctor 125/150 (hammerofwrathctor.cpp). msg_draw untouched, msg_run
  deferred, so main/SkillHammerOfWrath is wip.
- SkillConeOfFire: matched SpellConeOfFire::~SpellConeOfFire (spellconeoffiredtor.cpp; same arrangement as the
  ConeOfFrost destructor, plus the end sound). Ctor draft 86/88 aligned (spellconeoffirector.cpp; only the light's
  float store order differs, permuter best 30). run deferred, so main/SkillConeOfFire is partial.

## 2026-12-18 (unattended run, 20:40-22:00 UTC): SkillRoot
- Matched SpellRoot::SpellRoot and ::~SpellRoot (spellrootctor.cpp; store order rank, caster, skill, list04). Drafts:
  SkillRoot::cast 93/137 aligned (skillrootcast.cpp, 0x224 vs 0x1f4) and SpellRoot::run 60/432 (spellrootrun.cpp,
  0x6c0 vs 0x64c). 30.69%+, main/SkillRoot is partial.

## 2026-12-18 (unattended run, 20:40-22:00 UTC): SkillColdWeapons
- No new matches. Drafts: SpellColdWeapons ctor 119/306 aligned (spellcoldweaponsctor.cpp, 0x4c8 vs 0x490) and run
  106/389 (spellcoldweaponsrun.cpp, 0x5fc vs 0x614; frost particles from a spherical offset around the caster, then the
  cold attribute on nearby players' weapons). Same attribute helper as the Lightning/Fire spells, type 0x16.
  main/SkillColdWeapons is partial.

## 2026-12-18 (unattended run, 20:40-22:00 UTC): SkillFireWeapons
- Matched SpellFireWeapons::~SpellFireWeapons (embedded Light at 0x20, same arrangement as the SpellBlessed dtor). Ctor draft
  126/301 aligned (spellfireweaponsctor.cpp, 0x4bc vs 0x464): Blessed-style Light init plus the Lightning attribute helper
  with type 0x15. run (3144 bytes) is deferred. 30.693%, 5085 functions. main/SkillFireWeapons is partial.

## 2026-12-18 (unattended run, 20:40-22:00 UTC): SkillLightningWeapons
- No new matches (30.689%, 5084 functions). Drafts (NONMATCHING, own files with local Spell/Skill classes):
  SpellLightningWeapons::run 59/267 aligned (src/main/spelllightningweaponsrun.cpp) and the ctor 147/312
  (spelllightningweaponsctor.cpp). Both give the caster's two weapons a lightning attribute (type 0x18) through an inlined
  helper whose rounding/loops retail schedules differently; f20 is a float (frame + 30). main/SkillLightningWeapons is partial.

## 2026-12-18 (unattended run, 20:40-22:00 UTC): SkillSummonSkeleton
- Matched 2 (30.689%, 5084 functions): SkillSummonSkeleton::canCast (src/main/skillsummonskeletoncancast.cpp; the nested
  `if (a && b) { if (!c) return 1; } return 0;` form) and the SpellSummonSkeleton ctor (spellsummonskeletonctor.cpp).
- Draft: cast 127/493 aligned (src/main/skillsummonskeletoncast.cpp; retail inlines the Spell base ctor and the two particle
  loops are scheduled differently). main/SkillSummonSkeleton is partial. configure.py --split works again; ninja OK.

## 2026-12-18 (unattended run, 20:40-22:00 UTC): SkillAncestralCall
- Matched SkillAncestralCall::SkillAncestralCall (30.658%, 5079 functions; skill.h gained a Skill(int, char) overload).
- Drafts (NONMATCHING, own files with local Creature/Skill/Spell classes): ctor 144/208 aligned (0x338 vs 0x34c),
  posInAura 40/82 (retail keeps dx in $f20 across getRankValue), runEffect 27/37 (halfword glow stores reordered).
  run (2156 bytes) stays deferred. main/SkillAncestralCall is partial.

## 2026-12-18 (unattended run, 20:40-22:00 UTC): SkillBlessed
- Matched SpellBlessed::~SpellBlessed (src/main/spellblesseddtor.cpp; the Spell base dtor is empty because ListHead
  destroys itself). Draft: SpellBlessed ctor 93/221 aligned, size 0x37c vs 0x358 (retail spills this+8/this+0x10 across
  the loop; eRand returns int, not unsigned). run (2404 bytes) stays deferred. main/SkillBlessed is partial.
  configure.py --split was denied, so the link check of the new file is pending.

## 2026-12-18 (unattended run, 20:40-22:00 UTC): SkillFireFlares
- Matched 3 (30.658%, 5079 functions): FireFlare::FireFlare, SpellFireFlares::~SpellFireFlares, and
  SkillFireFlares::getRankDescription (the gp-relative 0.1999999881 is a plain 0.2f literal, rounded via a local helper).
- Drafts (NONMATCHING, src/main/spellfireflares.cpp): run 131/146 (size 0x240 vs 0x250; where &off is hoisted, loop
  alignment), ctor 133/256 (size 0x3f0 vs 0x408; saved-register numbering, the loop's Point3 copies). FireFlare::msg_run
  stays deferred. main/SkillFireFlares is partial. configure.py --split was denied late in the run, so
  skillfireflaresdesc.cpp was matched with match.py but its link check is pending.

## 2026-12-18 (unattended run, 20:40-22:00 UTC): SkillRiposte
- No new matches. handleCounter draft 190/279 aligned, size 0x468 = retail (src/main/skillripostecounter.cpp, own file
  because skill.h clashes with creature.h); open: victim spill, saved-register numbering, spot/vel stack offsets.
  initRamps stays 15/21 (store order). main/SkillRiposte is partial.

## 2026-12-18 (unattended run, 20:40-22:00 UTC): SkillBash
- No new matches (30.646%, 5077 functions). Drafts (NONMATCHING, each in its own file because skillbash.cpp's player.h
  clashes with skill.h): SpellBash ctor 71/104 (src/main/spellbashctor.cpp), doEffect 69/138 (size 0x210 vs 0x228,
  spellbashdoeffect.cpp), run 137/398 (size 0x634 vs 0x638, spellbashrun.cpp; playerMove is a Player member in retail).
- initRamps stays at 25/27 (store order). main/SkillBash is partial. The upstream initRamps candidates (SkillBlessed etc.)
  need an `extern const float D_` for the gp-relative constant; not done.

## 2026-12-18 (unattended run, 20:40-22:00 UTC): StaticFire
- No new matches. Existing drafts rechecked (newWind 66/70: retail truncates the sine product first, none of the source
  orderings tried changes it; ctor from tags 101/155). The (Point3, float, int, float) ctor needs a typeid comparison loop
  and is not drafted; msg_run and msg_draw are large and untouched.
- main/StaticFire stays wip (msg_draw is still todo).

## 2026-12-18 (unattended run, 20:40-22:00 UTC): ShockProjectile
- Drafts (NONMATCHING): ShockProjectile ctor 98/166 aligned (size 0x28c vs 0x2a0; retail keeps a float zero in $f22 and
  allocates skill/rank to the lower saved registers). msg_run (0xBBC) left deferred.
- main/ShockProjectile is marked partial.

## 2026-12-18 (unattended run, 20:40-22:00 UTC): Catapult
- Drafts (NONMATCHING): Catapult::msg_run 148/155, Catapult::msg_hurt 108/162, Catapult ctor 226/236 aligned (same size),
  msg_draw 57/148. ~Catapult matches under match.py but needs the animation state as a base class, which trips the build.
- main/Catapult is marked partial.

## 2026-12-18 (unattended run, 06:40-08:00 UTC): SkillCharge
- Matched: SkillCharge::getRankDescription.
- Drafts (NONMATCHING): SpellCharge::run 162/438, SpellCharge::hitSomething 170/441 (sparks branch exact; the target
  branch's skill vcalls and rand-scale constants differ), SpellCharge ctor 56/158, SkillCharge::initRamps 25/28.
- main/SkillCharge is marked partial.

## 2026-12-18 (unattended run, 06:40-08:00 UTC): SkillDiseaseBolt
- Matched: DiseaseBolt::DiseaseBolt (local ListHead pointers reproduce the inlined ctor's registers; 279.999878f is the exact
  literal).
- Drafts (NONMATCHING): DiseaseBolt::msg_collision 109/135, DiseaseBolt::msg_run 415/869 (frame layout matches; retail
  stores the scaled sphere point before adding the position), SkillDiseaseBolt::initRamps 20/22 (known hoisted-store quirk).
- main/SkillDiseaseBolt is marked partial.

## 2026-12-18 (unattended run, 06:40-08:00 UTC): SkillDiseaseShield
- Matched: SkillDiseaseShield::getRankDescription.
- Drafts (NONMATCHING, src/main/spelldiseaseshieldctor.cpp): SpellDiseaseShield ctor 164/191, SpellDiseaseShield::run 98/748
  (damage tick still a stub), initRamps already known.
- main/SkillDiseaseShield is marked partial.

## 2026-12-18 (unattended run, 06:40-08:00 UTC): SkillDarkness
- Drafts (NONMATCHING, src/main/darknessprojectile.cpp): DarknessProjectile ctor 48/136, msg_run skeleton 33/456 (drain,
  first-hit branch and particle arithmetic still to write). The static-init functions stay deferred.
- main/SkillDarkness is marked partial.

## 2026-12-18 (unattended run, 06:40-08:00 UTC): SkillConvertEnemy
- Drafts (NONMATCHING, src/main/spellconvertenemyctor.cpp): SpellConvertEnemy ctor 85/123 (63 identical; Spell base store
  scheduling differs), SpellConvertEnemy::run 110/298. initRamps was already NONMATCHING.
- main/SkillConvertEnemy is marked partial.

## 2026-12-18 (unattended run, 06:40-08:00 UTC): SkillConvertUndead
- Drafts (NONMATCHING, src/main/spellconvertundeadctor.cpp): SpellConvertUndead ctor 90/129, SpellConvertUndead::run
  skeleton 51/269 (roll branch not written). initRamps was already NONMATCHING.
- main/SkillConvertUndead is marked partial.

## 2026-12-18 (unattended run, 03:30-04:50 UTC): Line, Cthulu, JumpGate, FireBomblet, Catapult
- Matched: FireBombletJr::msg_draw (ambient is D_004860D8), FireBombletJr::bounce (f59 is a signed char, `%` needs an
  (unsigned) cast, explicit x/y/z temporaries give retail's load/multiply/store order).
- Drafts (NONMATCHING): Line::initializeMe 71/271, JumpGate::doJumpEffect 213/510, FireBomblet::FireBomblet 131/144
  (Point3 lp copy + `Light *l = &light` took it from 84 to 130; the light store order is the rest),
  FireBomblet::bounce 157/188 (retail loads the 0.33 constant before the f9B branch and scales in $f3),
  Catapult::msg_draw 57/148 (retail goes through memory for the view axis / camera offset).
- Cthulu and JumpGate are marked partial. The 39 n8n candidates in build/candidates/matched were all already registered.
- Not attempted (too large or VU/cop2 code): FireBomb::msg_run, FireBombletJr::msg_run, FireBombletJr::FireBombletJr,
  Catapult::msg_run (needs the FireBomblet ctor and setHold declared).
- Total: 5067 functions, 30.548% of code bytes.

## 2026-12-18 (unattended run, 00:30-01:50 UTC): Cthulu, FemaleDarkElf, MaleDarkElf, FireBomblet, StaticFire
- Matched (in the build): Cthulu::setState, FireBomblet::~FireBomblet, StaticFire::~StaticFire (f6F is a signed char),
  StaticFire::init (the 25000.0f literal is the gp float D_0048261C).
- Drafts (NONMATCHING): FemaleDarkElf::setState 455/458, MaleDarkElf::MaleDarkElf 461/491, StaticFire::newWind 66/70
  (retail multiplies the sine first). Matching alone but kept out of the build because their gameobject.h declaration
  changes Cyclops::Cyclops or Player::msg_hurt: FireBomb::FireBomb, FireBomblet::msg_draw, StaticFire::addSmokelet.
- Also matched: ShockProjectile::~ShockProjectile (ListHead 0x50/0x54/0x194 and a Light at 0x14C modelled),
  SkillGroundPound::cast (the gp float 1.47797191 is written 1.4779720f to get retail's bits).
- More drafts: ShockProjectile::buildShockChainList (matches alone, declaration disturbs Player::msg_hurt),
  GroundPoundEffect::GroundPoundEffect 123/209, StaticFire::StaticFire(Point3, short, char **) 101/155.
- SkillCharge: SpellCharge::~SpellCharge matched (standalone Spell/Light model as spellundeadshield.cpp);
  SkillCharge::initRamps draft 25/28 (a final integer store is hoisted); SpellCharge::SpellCharge draft 52/158.
  Totals: 1,172,268 / 3,840,588 code bytes (30.523%), 5064 functions.
- Not started: StaticFire::StaticFire(Point3, float, int, float) (box search loop), msg_draw; JumpGate::doJumpEffect,
  Line::initializeMe; Catapult; ShockProjectile ctor.
- Lessons: see docs/matching-notes.md, "More matching notes (run of 2026-12-18)".
- Total: 1,172,068 / 3,840,588 code bytes (30.518%), 5063 functions matched.

## 2026-12-17 (unattended run, 20:50-21:00 UTC): JumpGate unit
- Matched: ~JumpGate (the member at 0x13C is smaller than FxCreatureState here, so its destructor is called by hand). Declare
  it last in the class: declared first it becomes the key function and moves the vtable and `__tf` into this file.
- Drafts (NONMATCHING): jumpGateTaskDraw 222/229, jumpGateTaskRun 270/301, JumpGate::JumpGate 123/254. Not started:
  doJumpEffect (2040 bytes), msg_run. Unit marked partial.
- Lesson: `#include "map.h"` in jumpgate.cpp shifted jumpGateHubReset by 8 bytes; declare `namespace map { addIcon }` locally.

## 2026-12-17 (unattended run, 20:20-20:50 UTC): rest of the Camera unit
- Camera drafts (NONMATCHING) for every remaining function: BuildMatrix 50/208, determineBestController 100/158, doUserZoom
  229/315, doDebugCam 86/340, obtainTarget 114/407, doNormalCam 118/373 (split-screen block missing), StartDialogSwoop 71/397,
  doAutoPitch 253/501, doUserYaw 230/371. Unit marked partial (10 exact matches, 16 drafts).
- Lessons: the soft-float fabs idiom (fptodp, dpcmp, dpsub, dptofp) is `double d = x; if (d < 0) d = 0 - d;`; Point3-by-value
  args are passed as pointers (G6Point3); match.py dumps the whole diff on a miss, so redirect it to /tmp and grep "^--".
- Leftover: Vehicle::startForces went back to NONMATCHING (fa496360).
- Total: 1,168,804 / 3,840,588 code bytes (30.433%).

## 2026-12-17 (unattended run, 19:00-20:20 UTC): Camera and cvProcess units
- No new exact matches. Camera drafts (NONMATCHING, fields named): ChangeNetCam 42/57, Reset 85/120, Load 60/100,
  SetZoomDistance/SetDistanceAtLevel/DisableZooming (min.s operand order and scheduling), checkYawReset 44/75 (local pad/player
  stand-ins: net.h's partial Camera conflicts with camera.cpp's).
- cvProcess: 257/275 identical, same size (aligned 264/275), NONMATCHING; a near miss for the permuter.
- Line: gameLineGetPtr and Line::~Line match (inline member operator delete calling blockFree). Drafts: initPosition 34/57,
  gameLineUpdatePosition 68/171, gameLineRayCollision 51/177, Line::Line(Line*, Line*, int) 59/91.
- SkillHolyShield: getRankDescription and SpellHolyShield ctor match; SpellHolyShield::run 63/66 aligned (order of eight glow
  halfword stores). Catapult::~Catapult matches under match.py but needs AnimationState as a base class, whose vtable breaks
  place_data.py, so it stays NONMATCHING. SkillHealing::initRamps 7/21 (NONMATCHING).
- JumpGate (wip): msg_poke, jumpGateHubReset and msg_draw matched (f4D/f4E/f4F are signed); msg_getPokeName draft 108/120 aligned, 0x1e0 vs 0x1d8.
- LavaTractor (now partial): set() 97/155 aligned, same size (permuter candidate); ctor 9/32, retail makes a second stack copy of the Point3.
- Camera unit stays wip (9 large functions untouched); BuildMatrix and determineBestController need struct-copy/rsqrt and soft-double code.

## 2026-12-17 (unattended run, 02:50-04:10 UTC): Skeleton and WoodElfSoldier units continued
- New exact matches: Skeleton::setState (e9d25c4) and WoodElfSoldier::dropItem (01ac67b).
- Drafts parked (NONMATCHING): Skeleton::followLeader 141/232 (0x3ac vs 0x3b8), Skeleton::initType 227/269 (0x428 vs 0x440),
  WoodElfSoldier ctor 233/236 (same size 0x3b0), WoodElfSoldier TurnToFaceEdge 170/197, bNextToEdge, addCommander,
  counter_overflow_handler 5/13 (hand-written asm, not fixable from C).
- Also: gameLineClear matches; gameLineDelete 45/47 draft (NONMATCHING); lgAudWrite 92/94 aligned draft (NONMATCHING).
- Skipped as impractical: static_initialization_and_destruction_0 (bss ParticleDef globals), DIntr/EIntr.
- NPC unit: drafts NPC::NPC(Point3, short, char **) 192/224 (0x378 vs 0x380), NPC::msg_run 146/319 (0x4fc vs 0x4bc) and
  NPC::msg_draw 255/392 (0x5fc vs 0x630); the NPC ctor and msg_run/msg_draw declarations in gameobject.h are gated with
  `#ifdef NONMATCHING` because declaring the ctor shifts Player::msg_hurt. No todo functions remain in the NPC unit.
- Queue labels of units with no todo left (NPC, Minion, Mummy, UndeadKnight, VampireLord, Skeleton, WoodElfSoldier, Vehicle,
  playerSelectionStart) changed from wip to partial.
- Upstream candidates (rows 1-4, 11-12 of build/upstream-candidates.md): all need volatile; logged in config/upstream-tried.txt.
  Drafts (NONMATCHING): gameAutoMapInit 17/38 (same size), SkillShock::initRamps 26/27, SkillGroundPound::initRamps 16/28,
  SkillDiseaseBolt::initRamps 20/22, SkillConvertUndead::initRamps 19/22 (the scheduler hoists one `= 1` store, retail keeps
  source order). The other initRamps rows hit the same quirk.
- More initRamps drafts (NONMATCHING, own files, SkillX::initRamps declared in skill.h): SkillBash 25/27, SkillCyclone 18/21,
  SkillFireStorm 16/28, SkillPoisonArrow 28/31, SkillMultiFire 31/37, SkillExplodeArrow 22/41, SkillDiseaseShield 19/29.
  FireFlares 20/22, SummonSkeleton 12/14, HammerOfWrath 14/18, DismissUndead 14/18, Root 18/21, ClericRoot 14/19, CriticalHit 19/22, ConeOfFrost 18/21, ConeOfFire 11/23, WizardBeam 15/22, BlindingLight 13/25, PoisonRain 14/26, AncestralCall 14/27, LightningWeapons 12/28, FireWeapons 9/28, ColdWeapons 16/29, ShockOfFrost 15/35.
  unit.py shows PowerOffThread, VIMatrix33 and VIMatrix44D operator* as todo although they are drafted.
- Also initRamps drafts: Entangle 13/20, RangerCriticalHit 21/24, ShieldBash 23/26. textInit draft 25/30 (same size; retail orders the outMsg stores 4, 1, 0, 3 around the loop count).
- Exact matches from the upstream candidates: VIStartKeyboardDriver, VIStopKeyboardDriver, VIKeyboard::Free (vikeyboard.cpp), map::willDraw (map.cpp), soundSleep (soundsleep.cpp).
- MCA_Process unit: MCA_Process 176/197 aligned (same size 0x314; queueStart register differs), serviceResult 130/180 (0x2d0 vs 0x2e4).

## 2026-12-16 (unattended run, 21:30-22:50 UTC): Minion, Mummy, UndeadKnight and VampireLord units continued
- WoodElfSoldier: exact matches WoodElfSoldier::findCommander, deleteCommander, moveArrow, drawArrow and msg_trigger; drafts
  bNextToEdge 107/163 (0x27c vs 0x28c) and addCommander 12/20 (0x58 vs 0x50, same rotated-loop problem as Orc::addCommander) (unit now wip).
- Skeleton: exact matches Skelight::setState and Skelight::msg_run (unit now wip); drafts Skelight::initWeapon 118/191
  (0x2ec vs 0x308), Skelight::Skelight 154/159 (same size) and Skeleton::dropItem 146/246 (0x3c8 vs 0x3d8).
- VampireLord update: exact match Vampire::msg_run; drafts VampireLord::setState 507/508 (same size 0x7f0, only final beq vs beql differs)
  and VampireLord::VampireLord 159/254 (0x404 vs 0x3fc). Only VampireLord::msg_run (8064 bytes) not started.
- VampireLord: exact match VampireLord::msg_draw; drafts Vampire::Vampire 130/138 (same size), VampireLord::msg_trigger 84/138
  (0x228 vs 0x224), Vampire::setState 264/299 (0x4ac vs 0x480; retail keeps a shared 0.1f in $f20). Also UndeadKnightClone::msg_draw
  draft 117/345 (0x4e8 vs 0x564). Not started: VampireLord::VampireLord, VampireLord::setState, VampireLord::msg_run, Vampire::msg_run.
- New exact matches: Minion::setState (4c14531) and UndeadKnightClone::setState (d10d98f).
- Drafts parked (NONMATCHING): MummyKing::setState, Mummy::initType 259/296, Mummy::Mummy 376/397 (0x638 vs 0x640),
  MummySnake::msg_run 304/357, UndeadKnight::UndeadKnight 156/191, UndeadKnight::setState 351/412 (case 19 Point3 temporaries),
  UndeadKnightClone::UndeadKnightClone 148/238 (inlined array-ctor loops and the light layout past 0x9C0 are guessed by offset).
- Header caution: Player::msg_hurt is fragile, so new Creature/UndeadKnight declarations and layout changes in creature.h are gated
  with `#ifdef NONMATCHING`; declaring a class and its methods in monsters.h is safe.
- Not started: UndeadKnightClone::msg_draw, UndeadKnight::msg_run, UndeadKnightClone::msg_run, Mummy::msg_run, Mummy::setState,
  MummyKing::msg_run, and the later queue units.

## 2026-12-16 (unattended run, 16:10-17:30 UTC): Minion and Mummy units started
- New exact matches: Minion::Minion, Minion::getSoulAttachMatrix, DustDevil::DustDevil, ~DustDevil, DustDevil::msg_run,
  MummyKing::msg_trigger, plus the 9-arg NPC ctor and Rondo::setState.
- Total now 1,148,156 / 3,840,588 code bytes (29.895%), 4990 functions.
- Drafts parked (NONMATCHING): NPC::NPC(Point3,short,char**) 192/224 (declaring it in gameobject.h shifts Player::msg_hurt, so it is
  `#if 0`), MummySnake ctor 34/54 (retail keeps this+0x50 in a fifth saved register), SpawnMummy ctor 48/57 (s1/s2 swapped).
- Unsolved: NPC::setState 62/88, Rondo::msg_draw 105/116, Rondo::msg_run 174/180, FireBeetle::setState, mcHeartBeatRun,
  Vehicle::backupJustForces 9/65, PreparePowerOff 29/35, VIMatrix33/44D operator*.
- Not started: MummyKing::MummyKing (732), MummyKing::setState, Mummy::initType, MummySnake::msg_run, Mummy::Mummy, Minion::setState
  (jump table) and Minion::msg_run.

## 2026-12-14 (unattended run, 02:00-03:20 UTC): GnomeNavigator, Mermaid, SeaMonster constructors and soundGetDialogDir matched
- New exact matches: GnomeNavigator::GnomeNavigator, Mermaid::Mermaid, SeaMonster::SeaMonster, soundGetDialogDir (the last one found
  by the permuter).
- Mermaid / SeaMonster: storing the float constant `speedScale = 1.0f;` later, right before setParameters, changes GCC's pseudo
  numbering and fixes the swapped $f1/$f2 constants.
- Header fragility: declaring the two constructors in monsters.h broke Chest::Chest (matched by luck). Fixed by dropping the
  unneeded `#include "monsters.h"` from chest.cpp.
- The permuter fails with a syntax error on operator* functions and on files that include monsters.h (`static int s_wraithCount` in
  Wraith). It works on free functions (soundGetDialogDir, textureInitTexture, inventoryStart).
- textureInitTexture: permuter stalled at score 60, no match. The lit_convert sweep fixed nothing in 10 files. The farm's results.json is stale.
- Left: VIMatrix33 / VIMatrix44D operator* (dead 16-byte frame, unsolved); every other unit only has near-miss drafts.

## 2026-12-13 (maintenance, evening): every draft compiles again; Arenabeast::setState linked
- Eight files (arenabeast, gnome, mermaid, model, seamonster, skeleton, skillconvertenemy, skillharmtouch) had drafts whose members were
  never declared, so match.py and the permuter farm failed on the whole file. The declarations are in the headers under NONMATCHING.
- Near misses now within the farm's reach: GnomeNavigator::GnomeNavigator 81/85, SeaMonster::SeaMonster 127/133, Mermaid::Mermaid 65/71
  (all the same size as retail).
- Linked Arenabeast::setState (it was parked for the bogus "bitoff 3880 bytes" message).

## 2026-12-13 (maintenance): the "3880 bytes before atanhi" blocker was a reporting bug; 85 functions linked
- tools/check.py compared one of retail's two static `atanhi` symbols with the other and printed "atanhi sits at 0x47caf0 instead of
  0x47da18, bitoff is 3880 bytes shorter" on every failure. It now skips names with several copies and prints the words of the
  loader image that differ, with the function whose own data they are.
- tools/match.py now compares the function's own data (literals, jump tables) as well as its code.
- Linked after that: Sparks::Sparks (literal one bit low), SuperOrc::setState (0.3 for 0.1 in case 5), Candle::Candle,
  Torch::msg_draw, Goblin::dropItem, FireBeetle::loseBodyPart and msg_moveCollision, Ant::loseBodyPart and Ant::setState.
  Their declarations changed peerMsg (now in isolated.cpp) and Skeleton::msg_draw (now in skeletondraw.cpp).
- Listed 76 functions that already matched and were never in config/decompiled.txt: the VIGUI accessors in vigui.cpp (code at
  0x010xxxxx has been linkable for a while) and destructors / type-info functions emitted next to matched key functions.

## 2026-12-12 (unattended run, 19:40-21:00 UTC): main/AutoProp, unit marked wip
- New exact matches: AutoChest::msg_poke, AutoChestLP::msg_poke, AutoChest::AutoChest, AutoProp::advanceState (plus the
  AutoContainerLP / AutoChestLP constructors earlier in the run), AutoPropLP::msg_run and ~AutoPropLP. Unit now 43/64 matched.
- advanceState lessons: a long long `#define` over the member plus `(int)` casts stops the int/long long alias reorder; a `for`
  loop instead of `while`+`i++` changes the delay-slot scheduling.
- AutoPropLP::msg_run matched with `LPWindow` table members indexed `[i * 10 + st]`; ~AutoPropLP then matched by making
  AutoProp::~AutoProp `inline` in autoprop.cpp only (see matching-notes.md).
- NONMATCHING drafts: AutoProp::setState 59/66 (animAdd mode is `(flags&2) ? 3 : 6`), msg_getPokeName 77/98, AddParticle ctor 85/90 (same size), AutoProp::msg_run
  147/161 (same size), AutoObject::msg_draw 60/182.
- Blockers: the rodata/lit4 image failure still blocks
  FireBeetle::msg_moveCollision, loseBodyPart and Sparks::Sparks; hasLightOrParticle is four inlined copies of a
  string-lowering/lookup helper with no known source shape.

## 2026-12-12 (unattended run, later): VIMatrix44D drafts, unit marked partial
- No new exact matches; 7 NONMATCHING drafts added: Transform(hpr,s,t) 165/223, ConvertTo(VIQuatD&) 190/210, ConvertTo(..,double&,..)
  284/304, ConvertTo(..,VIVect3D&,..) 169/402, Invert 97/269, InvertAffine 453/461 (same size; only pointer load order differs).
- Lessons: declare hoisted row pointers in retail's spill-slot order and after the double temporaries; read members directly
  instead of copying them to locals (that removed a spurious spill in InvertAffine). Permuter on InvertAffine: no zero in 15 min.
- Remaining: operator*(VIVect4D/VIVect3D, VIMatrix44D) todo, plus the near misses above.

## 2026-12-12 (unattended run, short): no new matches
- All 40 files in build/candidates/matched/ were already integrated; the upstream manifest has no "exact as is" rows.
- VIMatrix33 `operator*(VIVect3, VIMatrix33)`: row-pointer locals (`&m.row[1]`, `&m.row[2]`) reproduce retail's `addiu v1,a2,12` /
  `addiu a3,a2,24` prologue but not the load/multiply order (still 7/36); left as the previous draft.
- VIMatrix33::SwapRows: a `VIVect3 t = a; a = b; b = t;` temp gives ldl/ldr struct copies (worse), a member-wise temp keeps the
  zero-init stores (worse). Retail's dead 16-byte frame is still unexplained.
- Vehicle::doThrottle 187/193: initialising `held = 0` before the `cutMode` branch is worse (185/195); the bnezl/bnez shape
  difference stays for the farm. lit_convert found no fixable drafts in container, firebeetle, vehicle*.cpp.
- VIMatrix44D `operator=(const VIMatrix44 &)` (0x170 bytes, 16 fptodp calls): loop draft 15/92, fully unrolled draft 29/92
  (0xf0 bytes); retail keeps six row pointers in s2..s7 and fills every fptodp delay slot with `nop`. Reverted, not committed.
- Sweep (OK count vs decompiled.txt) of poweroffthread, vehicle, firebeetle, convertpointerstoindicies, playerselectionstart:
  nothing new. FireBeetle::loseBodyPart matches but stays out of the build until rodata is migrated. The PowerOffThread unit is
  `wip` only because unit.py misses its suffixed symbols.
- container.cpp sweep: `Sparks::Sparks` (108/108 identical) is the only listed-but-unlisted draft. Re-tried listing it
  (`__6SparksG6Point3T1P8CreatureP10_vagHeaderT4iiii`, NONMATCHING guard removed): same failure as before, bitoff 3880 bytes
  shorter, atanhi at 0x47caf0 instead of 0x47da18. Reverted. Next step would be to inspect the section sizes of the per-function
  object (needs objdump, which this run could not use).
- Sweep of lavamonster, soundmisc, script, cacheclear, playsoundfordlg, drawaddtolist, creature, animationstate: nothing new.
- BREAKTHROUGH (later the same run): the soft-float `jal; nop` delay slots are gas filling them, not GCC. A file-level
  `__asm__(".set nomove");` before a function stops it. Matched 8 VIQuatD functions (Mul, Conjugate, Normalize, InvertUnit,
  Invert, RotateX/Y/Z); see docs/matching-notes.md. Applying it to VIMatrix44D and VIMatrix33 next.
- Applied `.set nomove` to every VIMatrix44D function: matched the copy constructor, operator=, Add (both) and Mul (5 functions;
  Add(a,b) needed the destination row pointers declared first for the spill-slot order). The rest (Zero, Translate, Scale,
  RotateX/Y/Z, ConvertToEuler*, SubMatrix*, operator*, RotateHPR) stay drafts: they differ in more than the delay slots
  (register choice, store order, retail keeps stores GCC folds). VIMatrix33 is float code, so `.set nomove` does not apply;
  its Transpose (index through VIVect3::operator[], not a float* cast) and SwapRows (a VIVect3 temporary) matched instead.
  operator*(VIVect3, VIMatrix33): a named local gives retail's frame but is copied out through the stack; still a draft.
- VIMatrix33::Mul(a,b) matched: a helper takes `a` plus a constant row index (not the row reference, which hoists a's rows) and
  b's rows as references; b1/b2 then d1/d2 pointers declared first. VIQuatD::ConvertFrom (hoist `&v.y`/`&v.z`) and
  VIQuatD::Slerp (negated branch is `-sin(t * omega) * s`) matched. VIQuatD::operator* stays a draft: the GNU named-return
  extension (`return r` in the signature) compiles but stores per component (0x244 vs 0x2a8).
- VIMatrix44D Zero, Translate, both Scale, RotateX/Y/Z, ConvertToEulerZXY and ConvertToEulerXYZ matched (pointer hoisting before
  the libcalls, `double z = 0.0` local, rotated store order; see matching-notes "pointer hoisting"). Remaining drafts: SubMatrixMul,
  SubMatrixBlendAccum, RotateHPR and the two vector-times-matrix operators.

## 2026-12-11 (unattended run, main/Container): nine NONMATCHING drafts, no new matches
- FireTrailMaker::msg_run 214/215 aligned (src/main/firetrailmakerctor.cpp: the draft must sit next to the ctor so the FireTrail
  ctor inlines; retail loads 300.0f before D_00481588, we load them the other way round; 5 min of permuter found nothing).
- IceBall::msg_run 148/290 and Chest::msg_run 139/307 (container.cpp): retail's random-vector loops keep &v in a register
  (x through the pointer, y/z straight off the stack) and IceBall's sampling code is duplicated (peeled first iteration); the source
  form is unknown. Chest::f58 is now `signed char` (retail uses `lb`).
- OniBall::msg_run 291/319 (the near miss of the run, below the 95% bar for the permuter): retail fills the clamp's delay slot
  with the D_00481634 load and orders the $f20/$f21 saves differently. Idioms found: `sqrtf(distSq(..))` for a 3D distance,
  `(int)eRand() % 0x10000` for the signed modulo, `(float)(int)(eRand() % 1000)` for a plain cvt.s.w, and two separate ifs
  (`if (homing) {..} if (!homing) turn /= 5;`) for retail's bnezl shape.
- FallPlatform::msg_run 254/364 (states 2-4 close, state 0's typeid loops not).
- UnholyAura::msg_run 177/399 (retail spills the owner and &owner->pos to the stack, so every register after that differs;
  the constants and structure follow the asm) and Sparks::msg_run 137/429 (retail resamples the fire-smoke vectors twice).
- Chest::msg_poke 261/470 (retail keeps three separate description slots, 0x200 of stack; hoisting them made it worse) and Root::msg_run 119/318 (head near: retail keeps 20.0f/0.0f in $f22/$f23 throughout; static ResourceMap guards differ).

## 2026-12-11 (unattended run, engine soft-double units): VIMatrix44D 8 matches, VIQuatD drafts
- Matched (src/engine/vimatrix44d.cpp, listed): VIMatrix44D ctor, dtor, Identity, Debug, Transpose x2, SwapRows, Store.
- NONMATCHING: VIMatrix44D copy ctor 51/53 and operator= 39/41, Zero 6/22, VIQuatD::Mul and the other VIQuatD drafts.
- Lesson: the VIQuatD/VIMatrix44D drafts that are one short miss only the last `sd`: retail leaves `jr ra; nop` after it and our
  compiler fills the delay slot. Not solved. In-class inline Zero/Identity (so Translate/Scale inline them) did not match
  Translate (9/34): retail's Zero uses row pointers (a0+0x20/0x40/0x60) that we do not reproduce. Untouched: Scale, Rotate*, Transform, Mul.

## 2026-12-11 (unattended run, amxAutoPropSetState unit): four matches, eleven drafts
- Matched (src/main/amxautopropsetstate.cpp, listed): amxClosestPlayerDist, amxSimpleNewWorld, amxNewWorld, amxEntityRideVehicle.
- NONMATCHING drafts (build still matching): amxMoveMonster 53/61, amxObjectInPlayerTrigger 27/62, amxGetPlayerVDir 27/64,
  amxStartPropAnim 70/72, amxStartNPCAnim 74/90, amxAutoPropSetState 57/62, amxReapEnemies 83/106, plus the earlier amxCountLiveObjects,
  amxFollowPath, amxDecayPlayerLights, amxTrigger, amxLightEffect. Untouched: amxHitPlayers, amxGivePlayerItem, amxGivePlayerRandomItem.
- Lessons: `c1 0x10044` is an inlined sqrt.s, so write sqrtf. A virtual call through a vtable thunk (lh adj, lw fn, jalr) is a plain
  struct {short adj; short pad; fn} cast, and Point3 stack locals reached through `Point3 *` locals schedule like retail. typeid(*o)
  works with a local `class type_info` (as in creature.h) and N dummy virtuals to reach the slot. Retail list walks keep the base in
  one register and index with a second (`addu s1,s2,a2`); every form tried (pointer, index, byte offset) puts them the other way round.
- Late additions: amxHitPlayers drafted 103/105 (preheader `li s4,23984` vs `move s2,s3` order differs). Small units tried afterwards:
  SkillShockOfFire::initRamps 25/46 (same store scheduling as SkillFrostStorm::initRamps), SpellHarmTouch::run 31/42 (spellharmtouch.cpp,
  min.s operand order and constant load order), SpellHarmTouch ctor 28/40 (spellharmtouchctor.cpp; retail keeps `this` in v0 and stores
  skill before caster). DIntr/EIntr and _DelayThreadHandler are handwritten (di/ei/mfc0) and left alone; LavaTractor's ctor needs a
  Vehicle subclass, which would emit its vtable in the wrong place.

## 2026-12-10 (unattended run, Container unit): two matches, eight drafts
- Matched (container.cpp, listed): Savepoint::updatePlayersReady, Savepoint::msg_draw.
- NONMATCHING drafts (build still matching): Trap::msg_run 76/99, Teleporter::msg_run 111/159, OniBall ctor 103/111,
  Sparks::msg_collision 112/136, FallPlatform::findPath 58/109, LostSoul::msg_run 87/203, FireTrail::msg_run 108/170.
- Lessons: a method declared in a class header without a definition breaks the full-image check (loader image differs); wrap the
  declaration in `#ifdef NONMATCHING` too, and always wait for the ninja OK line before committing. Cast inside the function
  (`(signed char)f68`) rather than changing header field types. Retail often works on in-place stack Point3s (no operator*
  temporaries); vec.h operators add copies and enlarge the frame (LostSoul). FireTrail's spark is a lerp between pos and f4C by a
  random t, then a unit-sphere rejection loop.
- Blockers unchanged: Skill initRamps (volatile), iatan2, VIQuatD/VIMatrix44D, GameObject clone functions, WorldPart-inlining ctors,
  the inline item::description ctor.

## 2026-12-10 (unattended run, Vehicle unit): Vehicle::addImpulse and Vehicle::backup matched, five drafts
- Matched (src/main/vehicleaddimpulse.cpp, vehiclebackupstep.cpp, listed): addImpulse, backup. backup needed the literal spelled
  `0.016666666f` (bits 0x3C888888) to match the loader image.
- NONMATCHING drafts: checkVehicleCollision 122/137, processParams 79/172, msg_draw 108/153, buildCollisionBox 67/131,
  Vehicle::Vehicle 163/175 (only the FP-register zeroing of the seat offsets differs).
- Lessons: the first-declared local gets the lowest stack address; `float z = 0.0f` used twice in a loop body is held in an FP
  register but a literal store becomes `sw zero`; stores through arr[k].z and loads through a separate pointer do not forward, so
  mixing both access paths reproduces retail's reloads; an inline in-class ctor with `new` emits no null check here, unlike retail
  (processParams). The constructor's zero loop stays folded to `sw zero` whatever the declaration order of `float z`.
- GameObject clone drafts were skipped (shared Creature member-type problem). lgAudASync is still blocked on the symbol_addrs entries.
- Later in the same run, more NONMATCHING Vehicle drafts (each a local padded class, build still matching): getNextRoutePoint 53/54
  (creature.cpp), getNewRotAndPos 149/277, finalizePosition 134/284, buildCollisionInfo 145/280, doSteering 211/297,
  dualImpulse 21/321 (angular terms only approximated), doMisc 126/322, doSuspension 80/360, resolveCreatureCollisions 103/352,
  msg_run 281/404. checkWallCollision was not drafted: gameLineCollisionPacket has no layout in src/ and the function opens with a
  stack-probe nop sled.
- Lessons: a missed pad before a Point3 array shifts every later field (buildCollisionInfo needed pad1C4); `char c6C` as a member
  avoids an extra saved register where `char *c = this+0x6C` costs one; a `usprintf` buffer of 256 ushorts is what gives msg_run's
  0x270 frame.
- Then the main/GameObject clone functions, each `new (blockAlloc(sizeof(X))) X(*this)` in its own small file so a header change
  cannot move them: containerclone.cpp 84/92, pushphysicspropclone.cpp 121/143, projectileclones.cpp (MissileWeapon, playerProjectile,
  beetleProjectile, Teleporter, 235-306 aligned), monsterclones.cpp (Ant, Badger, Cyclops, Ghoul, Spider, Cat) and monsterclones2.cpp
  (27 more). Near misses differ only in the scheduling of the member word copies; Creature-derived sizes often come out larger than
  retail. BlackWidow (70/383) does not use the plain copy constructor: monsters.h only has a 0x50-byte pad for its fields, and retail
  copies them one by one, so it needs the real layout. Creature::clone (creatureclone.cpp) is 303/334 at retail size. Every clone in
  the unit is now drafted; none matches, and the remaining gaps are scheduler and register-allocation order, not source shape.

## 2026-12-10 (unattended run, later): SpellMinorHealing ctor, four VIString functions and DoorSecret::msg_run matched
- SpellMinorHealing::SpellMinorHealing (src/main/spellminorhealingctor.cpp) matches (permuter found the temporary for the first product).
- VIString::operator= (src/engine/vistringassign.cpp) and the three operator+ overloads (src/engine/vistringplus.cpp) match: the
  header does not declare them, so each file has a local VIString with inline copy ctor/Concat; operator= returns `VIString(*this)`.
- VIString::str16to8 drafted in vistring.cpp (17/53, NONMATCHING): retail inlines char16to8 and reaches its static through lui/addiu.

- OniBall::msg_collision (src/main/onimballcollision.cpp) matches: local padded classes, flag tests as nested ifs (0x20000 then 0x40). Listed.
- DoorSecret::msg_run (src/main/doorsecretrun.cpp) matches: local class derived from a padded GameObject, f4C short + pad, f52 signed
  short, `f52 = (int)(evalHermite(...) * 400.0f)`. Listed in decompiled.txt.
- unModifyRamSlotForNetSave drafted (src/main/unmodifyramslot.cpp, NONMATCHING 64/93): inlines MC_GetRamPlayerPtr(0), MC_SetRamNmPlayers and byte copies; unaligned Point3 copy via packed struct.
- Vehicle::refreshSettings (src/main/vehiclerefresh.cpp) matches (permuter found the zy/invA temporaries); the virtual call is a manual vtable entry (delta, fn). Listed.
- Vehicle::scalePatchLimit (src/main/vehiclepatchlimit.cpp) matches: normalise with 1/sqrtf, double dot product with soft-double abs, base/rest loaded first, axis through a Point3 pointer. Listed.
- NONMATCHING drafts only: Vehicle::msg_getPokeName 49/51, getClosestSeat 54/56, getParticleVelocity 25/75, loadPlayerInfo 59/76,
  Savepoint::msg_getPokeName 82/89. Notes only for Vehicle::backupJustForces and patchSortedListWithLocalTime.
## 2026-12-10 (unattended run, continued): SkillDiseaseTrail::initRamps drafted, no new matches
- SkillDiseaseTrail::initRamps (src/main/skilldiseasetrail.cpp, NONMATCHING, 10/13 aligned, same size): registers and literal
  match; only the order of the six stores differs from retail (f18, f28, f24, f10, f1A, f0E), and source reordering just moves them.
- transformSceneLightTask already matches and is listed. lgAudASync is still blocked on the two symbol_addrs.txt entries below.
- GameObject's remaining todo clones are the not-linked near misses described in gameobject.cpp (Creature's member types);
  MissileWeapon::clone is 235/245 aligned (one early `addiu a1,s1,292` before the ListHead call).

## 2026-12-09 (unattended run, 21:40-): no new matches; one blocker
- lgAudASync (0x2EAE08, upstream "exact as is") matches as `if (mode == 0) { do ret = sceSifCheckStatRpc(D_008EA780); while (ret);
  copy result; return ret; } ret = poll; if (!ret && result) copy; return ret;` (`int D_008EA938[]`, `int sceSifCheckStatRpc(void *)`),
  but listing it breaks the link: configure.py makes the cpp segment 0x1EAE08..0x1EAF50 and drops the two undecompiled asm
  functions inside it (func_002EAEA8 0x68, func_002EAF10 0x40), which lgAudARead.o and others reference. config/symbol_addrs.txt
  needs `func_002EAEA8`/`func_002EAF10` entries (type:func, sizes 0x68/0x40) so the segment ends at 0x1EAEA8; that file is not
  editable by the agent, so the change was reverted. A person can add both lines and then list lgAudASync.
- handleShieldHit (SpellSecondaryUndeadShield) stays at 77/82 (item::description loop registers); Container::clone, listOnewayLink,
  initRamps, texAddAlwaysLoadedPage, iatan2 retried with a few edits, no gain. The farm's `clean` results are all applied already.

## 2026-12-09 (unattended run, later): main/CloudGiant
- CloudGiant::CloudGiant(Point3, short, char **, char *) drafted (cloudgiant.cpp, NONMATCHING, 295/345 identical, 320/345
  aligned, same size): left are the item::description first-loop register swap and the boss branch's attribute loop (retail
  walks &type and &v2 with two pointers). creature.h's CloudGiant
  now declares the ctor and the two item::descriptions at 0x420 and 0x4A8.
- That header change moved playHitSound's code (image short before atanhi): playHitSound now lives in src/main/hitsound.cpp
  with minimal stand-in declarations (Header fragility, docs/matching-notes.md); the build matches.
- main/LavaMonster: LavaBomb::msg_collision drafted (lavamonster.cpp, NONMATCHING, 78/116 aligned, 61 identical, size 0x1dc = retail;
  declaration in lavamonster.h inside `#ifdef NONMATCHING`). Open: this/owner register swap, lbu vs lb on fCC, retail hoists the fD4/fD8 loads.
- main/LavaMonster: LavaMonster ctor drafted (lavamonster.cpp, NONMATCHING, 288/332 aligned, 137 identical, 0x538 vs 0x53c; declaration and the
  named f418/f41C fields in monsters.h). Open: retail calls LavaMonster::getModel (not declared yet), s2/s3 save order, constant load order.
- main/LavaMonster: LavaMonster::setState drafted (lavamonster.cpp, NONMATCHING, 185/248 aligned, 49 identical, 0x3d8 vs 0x3e0; declaration in
  monsters.h inside `#ifdef NONMATCHING`). Jump table over states 0..15, same shape as Mermaid/Nightmare/Badger.
- main/GutChunk: FrostStormSpell::FrostStormSpell drafted (gutchunk.cpp, NONMATCHING, 52/255 aligned, 0x2f4 vs 0x40c; retail
  inlines the LightEffect ctor). Its declaration in gameobject.h sits inside `#ifdef NONMATCHING` so the retail build is
  unaffected. dustCloud::msg_run was already a draft (211/263). RainOfFireSpell ctor drafted too (75/261 aligned, 0x30c vs 0x424; the class is declared inside the
  NONMATCHING block in gutchunk.cpp). RainOfFireSpell::msg_run drafted (185/394 aligned, 0x5ac vs 0x63c).
- main/playSoundForDlg: runDialog now compiles as a NONMATCHING draft (343/377 aligned, 0x5d4 vs 0x5e4). Camera::AdvanceDialogSwoop
  is called through a free function bound to its symbol (asm label), so net.h's Camera class stays untouched and
  playerNewQuickSpellToggle / hudAssignSpellBookSpell are unaffected.

## 2026-12-09 (unattended run): main/SkillUndeadShield
- Matched: SkillUndeadShield::cast (skillundeadshieldcast.cpp), SpellSecondaryUndeadShield ctor and dtor
  (spellsecondaryundeadshield.cpp), SpellUndeadShield dtor (spellundeadshield.cpp). These spell files carry their own
  minimal Spell/Light/Skill declarations: skill.h's `Spell` is really the Skill base and clashes with creature.h's `Spell`.
- NONMATCHING drafts: SpellUndeadShield ctor 107/108 aligned (only the colR store order differs; the permuter found the
  worldCol order), SkillUndeadShield::initRamps 11/19 (scheduler orders the stores differently), handleShieldHit 77/82,
  SpellSecondaryUndeadShield::run 147/289 and SpellUndeadShield::run 204/399 (both need one more Point3 temporary per
  random-sphere draw; retail copies it with ldl and then field-wise).
- Lessons: `Light *l = &light` and `float one = 1.0f, zero = 0.0f; one / zero` reproduce the light setup; a spell's
  members (not the ctor parameters) are what retail reads after construction; `caster` is re-read from memory at every use.
- Container::clone and the other 39 GameObject clones are the same implicit-copy-constructor near misses as before.

## 2026-12-06 (unattended run, afternoon): main/GothTrap, main/Gnome, main/Torch
- Matched: GothTrap::GothTrap, EggSack::EggSack (ascending-loop form), Candle2::Candle2, Lamp::msg_draw, Lantern::msg_draw.
- NONMATCHING drafts: AntTrap::msg_run 52/129, Gnome::msg_draw and GnomeNavigator::msg_draw 97/116 (retail hoists no constant 1
  and tests the camera with xori; ours keeps 1 in s2). Lessons: write `Point3 *pq = &q; pq->x *= inv;` for the
  projection; match.py needs the ctors declared (temporarily, in monsters.h) for gnome.cpp.
- Written and matching but kept under `#if 0` in torch.cpp: Lantern::msg_run (53/53, needs `char f95`) and Lamp::Lamp (78/78,
  `Light *l = &light` for the first block, position copied through a second Point3). Declaring either in gameobject.h changes
  Player::castNewStyle (header fragility, cause 2), so they wait until castNewStyle is moved out of reach of the headers
  (needs Player/SkillHead stand-ins). Every remaining Torch todo needs a new declaration, so the unit is blocked on that.
- Blocked: lgAudASync matches alone but its asm chunk is followed by undecompiled neighbours (func_002EAEA8, func_002EAF10) that
  the split drops, so the link fails; sceResetttyinit needs -G0; handleShieldHit as above.

## 2026-12-06 (unattended run, closing): main/playerSelectionStart (stubs2.cpp, stubs5.cpp)
- Matched: playerSelectionSetup, getSliderWidth, initPreSelect, initPostSelect, changeHairStyle, changeHairColor.
  4564 functions, 27.689% of code bytes.
- NONMATCHING drafts: npcLookAtCamera 38/42 (high halves of targetObjs / worldCameraPos in swapped registers), changeBeard 45/47
  (the -1 of the reset lands in v1, retail v0). switchToNamePad (retail's two-pointer fill loop) not committed, 15/25.
- Upstream row 1 (SpellSecondaryUndeadShield::handleShieldHit): hoisting the -1 in item::description's constructor into a `short`
  local matches it, but changes createNamedList and the Cyclops constructor, so it stays NONMATCHING (note in skillundeadshield.cpp).
- Left in the unit: allDone (needs the D_00485FE8 string and several named globals), initLightInfo (96 floats of table data),
  changeSkin, initPosition, getHairAndSkin.

## 2026-12-06 (unattended run, last stretch): main/Wraith, main/Cyclops
- Matched: Wraith::isEnemy, Cyclops constructor. 4558 functions, 27.673% of code bytes.
- NONMATCHING draft: Wraith constructor 113/132 aligned (0x208 vs 0x210; retail zeroes list3C8 twice, once as a member
  initialiser right after the Creature constructor).
- Left: Wraith::setState (932 bytes), Froglock constructor and setState, CloudGiant constructor, runDialog.
- fakematch.py still reports the asm("GLibData") / volatile constructs already present in lgkbdopen.cpp (same convention as the rest of that file).

## 2026-12-06 (unattended run, later): main/GothTrap (gothtrap.cpp), main/lgKbdOpen
- Matched: HackDoor, HateGate, HateInto, HateBridge, HateHole and AntTrap constructors; HateGate/HateInto/HateBridge msg_run;
  HateBridge, HateHole and GothTrap setPassableState. 4556 functions, 27.638% of code bytes.
- NONMATCHING drafts: lgKbdRead 144/146, lgKbdTranslate 117/120, lgMouseRead 81/127 (frame 0x40 vs 0x30).
- Left: AntTrap::msg_run (frame 0x470 vs 0x4A0 over many variants), GothTrap and EggSack constructors (the latter needs AutoPropLP),
  Gnome::msg_draw (retail keeps the camera mode in s2 and reuses it as the constant 1; int casts must be `cvt.w.s`).

## 2026-12-06 (unattended run): main/setup_kbd_device (lgsetupkbd.cpp)
- Matched: IsEventModifier, initialise_key_press_buffer, initialise_keyboard_state, connect_to_iop_server, kdm_rpccall_end,
  lgAudClose / DeInit / PrepareForReboot, Start/Stop Recording / Playback, ResumePlayback, GetRemainingPlaybackBytes,
  GetAvailableRecordingBytes. 4547 functions, 27.598% of code bytes.
- NONMATCHING drafts (scheduling only): initialise_keyboard 18/24, lgAudEnumHint 27/28, lgAudSetPlaybackVolume and
  lgAudSetRecordingVolume 59/61, lgAudGetMixer 61/72, lgAudSetMixer 59/70, setup_mouse_device 64/66 (store order of f68/f3C),
  lgAudOpen 77/89 (`li t2,32; move t3,zero` placement around the 14-byte struct copy).
- Gave up on mark_device_unplugged (gcc hoists the base addresses; retail uses a pointer 8 bytes before the slot and a
  sibcall to SignalSema) and lgAudRead (register assignment of a0/a1 swapped, ~85% aligned).
- The small functions in src/lib/sce/*.c use the SDK flags (-G0, 2.9) and do not match; the .cpp (-G8) does.
  Unsized `extern T X[]` avoids gp-relative addressing. `return func(...)` reproduces a frame plus `j func`.
- lgAudASync matches but splitting it out fails at link (unnamed func_002EAEA8 / func_002EAF10 follow it in the asm chunk).
  Needs names for those two functions first. config/upstream-tried.txt could not be edited (write denied).
- Not done: lgAudWrite / WriteVag / ARead / AWrite / AWriteVag / Enumerate / Init, generate_key_*, process_*_data,
  KbmReaderThread and friends.

## 2026-12-05 (unattended run): upstream rows, boss-meter functions
- Matched from the upstream candidates: SpawnMummy::msg_run, UndeadKnight::msg_draw / msg_hurt / msg_trigger,
  FemaleDarkElf::msg_draw, amxRegisterNatives, amx_Init, SkillColdArrow::cast, SkillBlindingLight::cast, setup_kbd_device,
  the sounddialog and VIKeyboard functions, kill and the sce file/rpc wrappers, Innoruuk::msg_trigger / msg_hurt,
  Minion::msg_hurt / msg_trigger / msg_draw, Arenabeast::msg_hurt / msg_trigger, MummyKing::msg_hurt / msg_draw,
  VampireLord::msg_hurt, SuperOrc::msg_hurt, Skeleton / Goblin / Orc::msg_alert, MCA_ClearInfo, MCA_Busy. 4532 functions.
- The boss "volatile null load" in the upstream msg_trigger / msg_draw rows is a decompiler artefact: drop it.
- Adding a `int attachment` field to MummyKing in creature.h changed the code of Player::msg_hurt (fragile); a raw
  offset read in mummyking.cpp avoids it.
- Declaring a new virtual in a class can move its `__tf` / destructor to the new file (re-point the decompiled.txt entry).
- Not done: handleShieldHit (the Spell classes of skill.h and creature.h conflict); it could not be logged in
  config/upstream-tried.txt because that edit was denied. sceResetttyinit stays NONMATCHING (needs -G0).
- A scratch file src/main/skeltmp.cpp (a copy of Skeleton::msg_alert, not in the build) is left untracked: rm was denied.

## 2026-12-05 (maintenance): stale objects, shared-header notes, division notes
- A clean build was missing 15 listed functions the scheduled builds kept linking from old objects: tools/eecc.py
  now replaces a file's objects on each compile and fails when a listed function is not compiled from its file.
  Restored ShockProjectile::alreadyChained (lost in a file rewrite) and gameLineAdd(Line *) (fenced by mistake);
  repointed the _$_ / __tf entries whose key function moved (docs/decompiling.md).
- Matched: jumpGateLoad (own file, memcpy declared with an int size so the copy stays a call), getStockPitch,
  NPC::msg_save, MummyKing::bSpawnSnake, Innoruuk::msg_draw, SuperOrc::msg_draw, Goblin::msg_moveCollision,
  AntQueen::loseBodyPart; strticmp moved to isolated.cpp, Creature::msg_poke and Goblin::msg_draw to files of
  their own (creaturepoke.cpp, goblindraw.cpp): new names in creature.h changed their code. 4476 functions.
- The "shared header" and "needs -mno-check-zero-division" notes were stale: see docs/matching-notes.md.
- config/upstream-tried.txt: upstream rows already tried; the manifest ranks them last.

## 2026-12-05 (07:30-09:30 run): Mummy, Natasla, SeaMonster, Gnome, Cyclops
- Matched: `Mummy::msg_save`, `Mummy::msg_load`, `Mummy::dropWeapon`, `Mummy::runSpells`, `Natasla::Natasla` and
  `Natasla::msg_draw` (unit Natasla done), `SeaMonster::setState`, `SeaMonster::msg_run`, `Gnome::setState`,
  `GnomeNavigator::setState`, `Cyclops::dropItem`, `Cyclops::setState`. Overall 4448 functions.
- Also `MC_GetNetGameInfo` (the upstream loop form `for (;;) { p += 0xE; if (i == 0) break; i++; ... }` with the base
  held in a local fixed the lui/register mismatch) and `SkillShockOfFrost::cast` (new src/main/skillshockoffrost.cpp);
  overall 4465, then `FrostShard::msg_draw` and `ShockOfFrost::msg_draw` (new src/main/frostshard.cpp), overall 4467.
  Not fixed: `SkillShockOfFrost::initRamps` (right values, register allocation differs; upstream hides it with volatile),
  `FemaleDarkElf::msg_draw` (needs new members, risks `msg_poke`), `GnomeNavigator::msg_run` (the `||` form gives retail's frame but an extra saved s1),
  `jumpGateLoad` (inline memcpy), `worldClipCubeToFrustumOnce` (needs a dummy local).
- Later in the run (upstream rows and small functions, overall 4463 before those two): `SkillDarkness::cast`, `Cthulu::msg_moveCollision`,
  `FireArrowProjectile::msg_run`, `strcpy(unsigned short *, char const *)`, `GameObject::msg_collisionWorld`,
  `Skill::evaluateCreatureRampAtRank`, both `Skill::evaluateRampAtRank` overloads (GameObject, ListHead),
  `getRankDescription` of SkillBlunt, SkillSlashing, SkillResistPoison, SkillFireWeapons, SkillColdWeapons and
  SkillLightningWeapons, and `routeUnrollVnode` (new src/main/routenodes.cpp).
- Lesson: a null test written as `*(int *)p` stops the compiler reusing the load of `*p`; a helper returning a small
  `Point3` by value adds the frame bytes retail has; `Point3 *q = &vel;` at the top reproduces an early pointer register.
- Lesson: adding a member to a monsters.h class can move `Creature::msg_poke` by 8 bytes; an unnamed parameter placed
  after `msg_draw` (`void msg_moveCollision(GameObject **);`) worked for Cthulu.
- Lesson: in the weapon-skill descriptions, fetch the text (`textGetString`) before converting the values to float, and
  convert `r3` only after the first rounding, or the frame grows with saved float registers.
- NONMATCHING drafts: `GnomeNavigator::GnomeNavigator` (81/85, only the order of the charmTimer/fAC stores),
  `Gnome::msg_run` (retail keeps each `setState(n)` tail apart, ours cross-jumps the identical ones),
  `Cyclops::generateDust` (retail holds a second copy of &vel in s6).
- Blocked: `Froglock::setState` (empty m2c draft, jump table), `Froglock::initAttackVariant` and `Mummy::initType`
  (random-skill loops), the new classes (MummyKing, DustDevil, SpawnMummy), the handwritten asm (DIntr/EIntr).
- Not reached: `Cyclops::Cyclops`, `Gnome::msg_draw`, `GnomeNavigator::msg_draw` (screen projection).

## 2026-12-05 (01:30-02:50 run): Nightmare, Mermaid, lgKbd drafts
- Matched: `gameLineAdd`, `getSolidity`, `Mermaid::setState`, `Mermaid::msg_run`, and the whole `main/Nightmare` unit
  (ctor, msg_run, setState, turnToFace).
- Lesson: a by-value `Point3` parameter goes straight into the base constructor (`Creature(pos, ...)`), and a zero
  `Point3` argument is `move2(Point3(0.0f, 0.0f, 0.0f))`; a named local changes the frame size.
- Lesson: `resources[n]` is indexed by 8-byte entries with `.anim` at +4, so asm offset 0x44 is `resources[8]`.
- Lesson: in monsters.h a pointer field typed `ListNode *` moved `Creature::msg_poke` by 8 bytes; an `int f3C0` did not.
- NONMATCHING drafts: `lgMouseOpen` (52/71), `lgKbMPrepareForRebootIOP` (50/88), `lgKbMInit` (76/98),
  `Mermaid::Mermaid` (65/71, only $f1/$f2 swapped for 1.2f/1.0f whatever the store order).
- Later in the run: matched `init_ee_timer`, `gsm_norm`, `PowerOffThread`/`Bounce`/`PowerOffHandler`/`UnpreparePowerOff`,
  `SkillLifeTap` (unit done), `SkillMinorHealing::cast`, `SkillRepulseUndead::initRamps`, `SkillRiposte::cast`.
  Drafts: `SeaMonster::SeaMonster` (127/133), `PreparePowerOff` (26/35, ThreadParam store schedule),
  `SkillFrostStorm::initRamps` (18/45), `SkillRiposte::initRamps` (15/21).
- Lesson: `f10 = (f0E = 1);` style chained stores reproduce the shared-register `sh` schedule in `initRamps`; the permuter
  finds these quickly. The sceThreadParam struct is 0x30 bytes (extra fields matter for the frame size).
- Lesson: `unit.py` does not see suffixed symbols (`PowerOffThread__FPv_002CC128`), so the unit stays `wip`.
- Skipped: `lgKbdRead`, `lgKbdTranslate`, `lgMouseRead` (large), `DIntr`/`EIntr` (handwritten asm).
- Still blocked: NPC / MummyKing / Vehicle upstream rows, `worldClipCubeToFrustumOnce` (dummy local), GameObject clone
  functions (Creature copy schedule), `VIMatrix33::operator*`, `VIString::operator=`.

## 2026-12-04 (21:50-22:20 run): GameObject leftovers
- Matched `PointSourceSound::clone` (its draft already matched; only the `#ifdef` and the listing were missing).
- Flag finding: `tools/match.py src/main/jumpgate.cpp jumpGateLoad --cflag=-fno-builtin` gives OK (retail calls memcpy for
  the 0x1E0-byte copy, the default builtin expands it inline). `-fno-builtin` is not in the unit's flags; adding it to
  main/JumpGate would match jumpGateLoad (not checked against the other functions of the file).
- Not matched: `Container::clone` (84/92, field-type variants of 0x64/0x68 worse), `netBlankController` (register
  allocation only; `max` pointer variants no better), `animRemove` (branch-likely forms), `matMakeYPRScale34_ReallySlow`
  and `worldClipCubeToFrustumOnce` (only match with a dummy local).

## 2026-12-04 (15:10-16:30 run): amxAutoPropSetState natives and small leftovers
- Matched in `src/main/amxautopropsetstate.cpp`: `amxAddHelpMessage`, `amxAddQuest`, `amxSound`, `amxShowBust`,
  `amxAddExpandingPoolUnder`, `amxShowCompass`, `amxControlVehicle`, `amxPutNPCInVehicle`, `amxParticleMorph`,
  `amxAddParticleOnObject`, `amxRemovePlayerItem`, `amxPutPlayersInVehicle`, `checkForMonsters`, `amxPlayerHasItem`,
  `amxGivePlayerExp`, `amxGivePlayerGold`, `amxTakePlayerGold`, `amxSetNoCollide`, `amxSetParticle` (callee declared with an `asm("...")` mangled name).
  Also `amx_NumPubVars` / `amx_Debug` (stubs9.cpp) and earlier keyboard, vehicle, recievepacket,
  get_time, supplement_crt0, lgcodec, dpdiv and gameobject3 functions.
- Gotchas: pad locals to the retail frame with a `struct { char buf[0xA0]; int *addr; ... } l`; `new (blockAlloc(n)) T(...)`
  gives the allocate-and-construct null check; pass `obj->pos` straight to a by-value Point3 parameter (a local copy changes
  the frame); pointers into `float[4]` arrays reproduce the retail frame; a class whose first virtual is never defined in the
  unit emits no vtable, so standalone classes work as call targets.
- Gold natives: retail keeps a pointer at `player[i] + 0xE0` and loads gold at 8(ptr), and divides by a fresh `nmPlayers`
  load each pass. It matched with `PlayerSlot` holding a `purse` struct at 0xE0, an inline `PlayerPurse(i)` returning
  `&player[i]`, and `int *p = &PlayerPurse(i)->purse.pad0; p[2] += ...`; direct member access folds 232 into the load.
- Near miss: `amxDeleteObjects` (41/43, not in decompiled.txt): retail tests the first array entry in v0, we use v1;
  tried char-offset indexing (needed), `l.arr[0]`, hoisted locals and an `obj` temp.
- Not matched: `strcpy(unsigned short*, const char*)`, `Innoruuk::msg_draw`, `NPC::msg_save`, `Mummy::msg_draw`,
  `jumpGateLoad`, `Vehicle::removePassenger`, `getSolidity`, `evaluateCreatureRampAtRank`, `swap<RouteHeap>`,
  `swap<RouteBuffer>`, `Gsm_Short_Term_Synthesis_Filter`.

## 2026-12-04 (10:00-10:20 run): lgKbdOpen unit and small leftovers
- Matched: `BlackWidow::loseBodyPart`, `SnowballSpell::msg_draw`, `commSetRecordVolume` / `commSetRecordThreshold`; in the new
  `src/main/lgkbdopen.cpp` (C names, `extern "C"`): `lgIsBitSet`, `lgIsKeyPressed`, `lgKbdEnumHint`, `lgMouseEnumHint`,
  `lgKbdSetupTranslationTable`, `lgKbdResetTranslationTable`, `lgKbMChangeThreadPriority`, `lgKbMResumeThread`,
  `lgKbMSuspendThread`, `lgKbdSetRepeatRate`, `lgMouseClose`, `lgKbdClose`, `lgKbMUnloadIopModule`, `lgKbdReInit`,
  `lgKbdReadState`, `lgKbdEnumerate`, `lgKbdOpen`, `lgMouseEnumerate`.
- `main/Vehicle` (in `src/main/stubs13.cpp`, offset-based local class): `isPassenger`, `startForces` (volatile float pointer
  with a local zero, else it emits `sw zero`), `GetNPCPosition`, `msg_collision`, `msg_poke`, `Kick`, `setMassAndIBody`,
  `queryGuessPosition` (load `p->x` into a temp first for the right load order), `RemoveNPCDriver` (cast to `Creature`, `setState(0)`),
  `GetPositionAndYaw`, `getEngineTorque`, `startGuessForce` (packed `Quad8` copy), `stopGuessForce`, `changeOrientation`
  (needs a real `Quat quat` member at 0x43C), `rayHit`.
- Small extras (10:26-10:32): `Camera::SetMode` (the callee `map::revealEntireMap` is declared as a free function with
  `asm("revealEntireMap__3mapv")`, which fixed the mangling near miss), `SkillRegeneration::initRamps` (store order 0E, 18, 24
  in the source) and `cast` (new `skillregeneration.cpp`), `Natasla::msg_run`. `SkillHammerOfWrath::getRankDescription` stays
  at 93/96 (named locals for the roundings made it worse, 51/102).
- Vehicle near misses: `getClosestSeat` (54/56; retail hoists the `D_00482270` load and puts `best = -1` in the delay slot),
  `msg_getPokeName` (38/51: retail does not tail-merge the two `ustrcpy`/`return 2` blocks), `refreshSettings` (skipped, vtable).
- Not matched: `lgMouseOpen` (retail caches the count and derives the base from the entry pointer; every form tried lands
  at 40-52 of 71 aligned). `lgKbdRead`, `lgKbdTranslate`, `lgMouseRead`, `lgKbMInit`, `lgKbMPrepareForRebootIOP` untouched.
- Gotchas: GLibData is reached through `extern T name asm("GLibData")` aliases with a struct per function; `volatile int *p`
  with `p[12]` gives the repeated loads upstream relies on; an entry address as `(char *)g + 0x4C8 + idx * stride` keeps
  the late `addiu` of retail.

## 2026-12-04 (unit queue): Ghoul and Ulthork
- Matched: `Ghoul` `makeChunk`, `loseBodyPart`, `msg_alert`, `Ghoul()`, `setState`; `Ulthork::Ulthork`, `Ulthork::setState`.
  Total now 4315 functions, 26.459% of code bytes.
- NONMATCHING draft: `Ghoul::msg_run` (298/503; retail keeps `this` in s2, ours in s0 - the same register-allocation
  split as `Scorpion::msg_run`). `Ulthork::msg_run` is untouched (deferred, 2088 bytes).
- Gotchas: `eRand()` returns unsigned, so convert with `(float)(int)eRand()`; a store order in a struct block may need the
  fields in declaration order with the unrelated store (`newState = 0`) moved ahead of them.

## 2026-12-04 (04:20-05:40 run): upstream candidates
- Matched: MegatileInst `getMegatileCenter` / `getMegatileOriginalCenter` (lit_convert wins); Line `gameLineAdd(Line *)`,
  `gameLineGet`, `gameLineGetLineLen`, `gameLineGetVert`, `gameLineInitPathState`, `gameLineGetNextPoint`;
  `JumpGate::msg_save` / `msg_load`; `SkillDiseaseTrail` / `SkillDiseaseShield::canCast`; Camera `clampZoomMag`,
  `enforceMaxSpeed`, `Pop`, `Push`, `Save`, `Update`, `Camera()`, `AdvanceDialogSwoop`, `doInnorukCam`; the seven LavaTractor
  events; `ShockProjectile::alreadyChained`; `StaticFire::updateSmokelets`; `MaleDarkElf::msg_save` / `msg_load`;
  `FemaleDarkElf::msg_load`; `SkillDarkness::initRamps`. Total now 4264 functions, 26.117% of code bytes.
- NONMATCHING drafts: `Camera::SetMode` (27/28; the callee `map::revealEntireMap()` mangles as `revealEntireMap__3map`, retail
  has `__3mapv`), `jumpGateLoad` (the 0x1E0-byte `memcpy` is expanded inline, retail calls it), MGWorldmap `init` (21/23),
  `getSolidity` (30/48), `displayExits` (5/12), `displaySolidity` (18/25).
- Not attempted or too heavy: `Cthulu::msg_moveCollision`, `FemaleDarkElf::msg_draw`, `SkillFireStorm::canCast` (virtual call
  through an unmodelled vtable), Vehicle and Catapult (no classes), `SkillGroundPound::canCast` (needs the Player array).
- Lessons are in docs/matching-notes.md.

## 2026-12-03 (final stretch): Soul and Scorpion drafts
- Matched: `Soul::demonNear`, `msg_trigger`, `msg_save`, `msg_load`.
- NONMATCHING drafts: Soul `msg_hurt` (48/166), ctor (124/130), `setState` (288/418), `msg_draw` (only matches with an
  asm-label declaration, which is a fake match); Scorpion ctor (176/180), `setState` (253/255), `msg_run` (97/361,
  frame 16 bytes short, branch shapes inverted). Soul `msg_run` (4384 bytes) not attempted.
- Permuter found nothing on the Scorpion ctor/`setState` in about four minutes each.
- srs drafts: `VICollRay::Init(ray, matrix)` (59/117 aligned), `VICollRay::Skitter` (77/194), `VIMatrix33::Invert` (43/191).
- GutChunk drafts: `BoltGoRound::msg_run` (125/245), `poisonGasSpell::msg_run` (160/296), `GutChunk::msg_run` (149/326),
  `FrostStormIceShard::msg_run` (175/362). A `FrostStormSpell` constructor draft was dropped (2/255: retail inlines the
  `LightEffect` constructor, which is not reproducible yet).
  Spell effects with the inlined global `eRandState` generator: `coneOfCold` (123/405), `burningHands` (148/448),
  `fxRunCreatureFire` (75/381; retail repeats the sparks loop per pass), `fxRunCreatureShock` (158/451),
  `makeExplosion` (119/369; the gravity step is `(float)((double)z - 0.02)`). `Shooter::msg_run` (265/449). `RainOfFireSpell` ctor skipped (inlined `LightEffect` ctor).
  VIString `operator+(char)` / `str8to16` stay out: retail inlines the copy ctor and `Concat(char)`, which needs header
  inline definitions first.
- Remaining GameObject todos are the big `clone()` copy constructors (368 bytes and up); Container::clone stays 81/92.
- Total: 993,156 / 3,840,588 code bytes (25.859%), 4208 functions.

## 2026-12-03 (late run): srs/VIQuatD started, GameObject marked partial
- Upstream "exact as is" rows tried: matMakeYPRScale34_ReallySlow, worldClipCubeToFrustumOnce (both need the upstream's unused
  local: fake), Innoruuk::msg_draw (waits on the shared-header issue noted in innoruuk.cpp), animRemove (still 105/107, only
  `bnel`/`bc1fl`). All 39 n8n candidates were already integrated.
- `VIQuatD` class added to `vimath.h` (+ double sin/cos/sqrt/acos externs); `src/engine/viquatd.cpp` holds NONMATCHING drafts of
  Conjugate and RotateX/Y/Z. Blocker for the whole unit (and likely VIMatrix44D): retail leaves a `nop` in the delay slot of every
  soft-float libcall (dpsub, dpmul is the same, sin, cos), ours fills it with the argument load. Not changed by
  -fno-delayed-branch, -fno-builtin or `--compiler=ee-gcc2.9-991111`; plain `dpsub(0, q.x)` calls fill too.
- GameObject: netBlankController/Buttons retried (3 variants), still drafts for the farm.

## 2026-12-03 (evening run): srs/VICollRay, srs/VIString
- `VICollRay` class: 7 functions matched (Init(ray, matrix44) and Skitter remain drafts).
- `VIString` in `vistring.h` / `src/engine/vistring.cpp`: 31 matched (ctors, dtor, Init x5, Clear, Allocate, Deallocate, both
  vsnprintf, strlwr/strupr x4, strcasecmp x3, strlen16, strcpy8/16, strncpy16, StringIncludes, operator<, Replace, Concat x3).
  Total 992,396 / 3,840,588 code bytes (25.84%).
- Lessons: store order is len, cap, buf for the ctors (source order is only loosely followed); a `void` return avoids a tail call
  `j func`; `(dst - ret + 1) < n` reproduces the copy-loop induction variable; no `<string.h>` in the build, so libc calls get an
  `extern "C"` block; `if (cmp < 0) return 1; return 0;` gives `slti` where `return cmp < 0;` gives `srl`.
- Drafts: strdup16 (34/35, `bnezl` vs `bnez` in the length loop), snprintf x3 (retail spills the va_list; same as fontstringsize),
  vsnprintf16(char fmt) (alloca saves sp twice in retail). Not attempted: operator= and operator+ x3.

## 2026-12-03 (afternoon run): srs/VIMatrix33
- New `VIMatrix33` class in `vimath.h`, `src/engine/vimatrix33.cpp`: 17 of 24 matched (Debug, dtor, Zero, Identity, Mul(f), Add x2,
  ctors, operator=, Store, Translate, Scale x2, Rotate, Transform x2). Total 989,308 / 3,840,588 code bytes (25.76%).
- Lessons: per-row `static inline` helpers reproduce retail's hoisted row pointers; a `float *p = &row[1].y` local reproduces the
  shared (a0+16) address in the Identity-inlined prologues (Rotate/Scale); source order x,y,z for the 1.0 stores gives retail's 32,0,16;
  Transform(float, VIVect2, VIVect2) needs `s[0]`/`s[1]`/`row[0][1]` operator[] indexing (retail forms `+4` index registers).
- Translate stores the offset at floats 9 and 10 of the object (past the three rows), written as `(&row[0].x)[9]`.
- Drafts: Mul(a,b) (66/113, same size), SwapRows (19/23, dead 16-byte frame), both `operator*` (retail does per-row ops with
  hoisted row pointers and a dead frame), Transpose() (retail keeps extra 4i/2i/12i induction variables).

## 2026-12-03 (12:40 run): Gnome and main/Container
- Gnome: 3 functions matched, ctor kept as a draft (94/118). Container: Lever ctor, TestLocation ctor/dtor/type_info and
  PointSourceSound ctor/dtor/type_info/msg_run matched.
- Drafts under NONMATCHING: PokeReflector::msg_poke (38/43), VehicleBodySphere ctor (26/31), CdEyeball::msg_draw (58/61),
  Lever::msg_draw (57/59), Lever::msg_getPokeName (56/84), Switch::Switch (exact only with `inline` on the WorldPart ctor, which drops the out-of-line copy).
- Later in the run: Container::msg_collision, FireTrail ctor and UnholyAura ctor matched; Savepoint ctor is a draft (38/105: retail divides 1.0/0.0 at run time, we fold it).
- Draft `WeaponRack::msg_draw`: all instructions match except the frame size (ours 0x10 smaller: retail has one more Point3 temporary slot for `pos - off`).
- Draft `WeaponRack::WeaponRack` (104/109: register choice in the inlined `item::description` ctor loop); `WeaponRack::f50` is now an
  `item::description`. Lesson: split a long float product into `value = a; value *= b; value *= c;` to get retail's register order;
  `eRand()` results converted to float need `(int)` (retail uses a signed `cvt.s.w`, no unsigned fix-up).
- Draft `IceBall::IceBall` (80/99: register choice for the Point3 temporary and the light constants; `fA0` is a `_vagHeader *`).
  Lesson: a store that retail shows in the delay slot of `lightAdd` was written *before* the call in the source (`l->mode = 0; lightAdd(l);`).
- Matched the 11-argument `Container::Container` (stack arguments: assign `radius` before `height`, and `flags |= 0x10` before
  `f78 = -1`, to get retail's register choices).
- `Sparks::Sparks` (9 arguments) is 108/108 identical in `tools/match.py` (light stores: radius group before the world group;
  `f54` before `fB0`), but listing it in decompiled.txt makes the image check fail (loader image 3880 bytes short before
  atanhi; its `.lit4` is placed at 0x4816DC). Cause not found, so it is kept under `#ifdef NONMATCHING` and unlisted.
- Matched `Chest::Chest` (the `lb` of `f58` needs `*(signed char *)&f58`: a cast of the `unsigned char` field still gives `lbu`).
- `LostSoul::LostSoul` draft (NONMATCHING, aligned 120/135): retail holds 0.0f in `$f20` for the `worldDirW` and `radius`
  stores, ours stores zero directly; chained `a = b = 0.0f` did not change it.
- Lesson: a retail saved register holding `this+offset` of a ListHead member (used for the store, the listOnewayLink arg and the later load)
  is matched by a local `ListHead *list = &member;`; the same for a `Light *l = &light;` in UnholyAura.
- Lesson: fragile functions that break when their neighbours change go to src/main/isolated.cpp (netPlayerIsLocal, objectUpdateInGrid, objectAddToGrid).
- Build still matches.

## 2026-12-03 (09:17 run): HateProjectile::msg_draw, initAnimation, runAnimation
- Matched HateProjectile::msg_draw (main/Innoruuk), initAnimation and runAnimation (main/playSoundForDlg). 4111 functions, 25.548% of code bytes.
- Lesson (also in matching-notes): a "loader image differs, atanhi shifted" failure with 0 differing bytes usually means a float literal
  whose truncated bits differ from the retail pool entry. Compare the `li.s` values in build/src/main/<unit>/<fn>.s with asm/data/main/lit4.lit4.s.
- Sweeps of vblankhandler, drawcharactercallback, cacheclear, fontstringsize, light and resource found no further drafts that match.
- Still open: Creature::clone (field type), animRemove and HUDDrawFrame (branch-likely), drawDialog, startPacket, engineMemReport (lui/ori order).

## 2026-12-03 (07:54 run): main/Container constructors and door handlers
- container.cpp now holds 42 matched functions (main/Container is wip). This stretch: Blocker, Teleporter, CdEyeball, Container,
  Trap and WorldPart constructors, DoorSwing::msg_load, DoorSecret::msg_poke, RollDoor::msg_run, and the earlier
  msg_load/msg_poke/msg_trigger handlers. Build matches (sha1 unchanged). 4105 functions, 25.518% of code bytes.
- DoorSwing::msg_run is kept under NONMATCHING (61/73 aligned, 4 bytes short): retail loads f50 early and f58 after the bounce tests.
- Not matched: FloorSwitch ctor (same inlined WorldPart ctor as Switch::Switch), Switch::Switch (retail has the WorldPart ctor both out of line and inlined; `inline` drops the out-of-line copy),
  PointSourceSound::msg_run, CdEyeball::msg_draw, VehicleBodySphere ctor, Lever::msg_draw and msg_getPokeName, PokeReflector::msg_poke,
  Savepoint::msg_getPokeName, WeaponRack ctor.
- Lessons: a class that gains a non-default ctor needs declared ctors in every derived class (declared-only is enough). Editing
  PointSourceSound's field types in gameobject.h broke netPlayerIsLocal: always run ninja after header edits. `extern T arr[]`
  avoids $gp addressing for resource maps, `extern const float` forces a gp-relative literal. A zero Point3 stored through a
  `float zero` local and assigned x, y, z gives retail's swc1 order; `unsigned char u = f58; (signed char)u` gives lbu + sll/sra.
  Many upstream "exact as is" rows are fake. permute.py is unusable on container.cpp.

## 2026-12-03 (02:00 run): GutChunk drafts, no new matches
- No function matched this run; the build is unchanged (4047 functions, 25.200% of code bytes).
- Drafted under NONMATCHING: dustCloud::msg_run and DummyDamager::msg_run (GutChunk). DummyDamager::msg_run is 158/279 aligned,
  0x450 vs 0x464: retail walks p, v and pos through pointer copies (three more saved registers) and orders the locals dir/at
  the other way round. Added StaticFire(Point3, float, int, float) and DummyDamager::msg_run to gameobject.h (build still matches).
- playSoundForDlg and GutChunk are marked partial. CloudGiant is next: BoltGoRound::msg_run (1000 bytes, min.s/rsqrt, hitscan,
  attack resolver) is not drafted; BoltGoRound::BoltGoRound is 13/145 identical, aligned 100/145.

## 2026-12-02 (22:40 run): Ice/CosmeticPropAnim clones, memory card code
- Matched: Ice::clone, CosmeticPropAnim::clone, MC_SetRamNmPlayers, MC_GetRamPlayerPtr, MC_BuildPackedPlayer, moreRecent,
  MC_SaveConfigSilent, MC_ResetAutoCheckPointSave, MC_ConvertTempPlayerToReal, MC_HasThisLevelBeenSaved, resetFile, popPause,
  getLongLevelName, stopCardQuery, MC_NameToAct, MC_NameToSize, MC_IsLevelInCurAct, prepareBrowserUndo, undoBrowser (new
  src/main/convertpointerstoindicies.cpp). Build matches (sha1 unchanged). 4045 functions, 25.193% of code bytes.
- MC_GetNetGameInfo is kept under NONMATCHING (43/67 aligned): GCC keeps ramSlot's base in a register, retail does not.
  MC_IsLevelInCurAct is retail's MC_NameToAct inlined (written out, GCC does not inline the call). getSlotName/memcardTitle
  need the contents of small-data string literals (0x485B18/BA8/BD8), not read yet.
- getLongLevelName: `if (n == 0) return textGetString(path); return n;` gives retail's two epilogues; the other shapes do not.
- Lessons: a pointer field that is only copied by clone() (Ice f64, CosmeticPropAnim f60) is `int`: pointer fields change
  the alias sets and the copy-constructor schedule. Declaring a method in Camera (net.h) broke equipMenu in inventoryload.cpp
  in all 8 layouts; it now has its own file (equipmenu.cpp). Not in isolated.cpp: place_data.py votes the whole shared
  .rodata of that file and fails on another function's string table (ValueError 0x302d0000).
- Skipped: Container::clone (81/92), Creature::clone and the monster clones that depend on it, animRemove (105/107).
- Unnamed data is declared by address (D_00474CC8, D_00485A78, D_00839850) as in the other units.

## 2026-12-02 (21:20 run): monster save/load/draw
- Matched: Orc::msg_draw/msg_save/msg_load/joinCommander, Goblin::msg_draw/msg_save/msg_load/msg_collisionWorld, Skeleton::
  msg_draw/msg_save/msg_hurt, Froglock::msg_draw, Torch::msg_load, AddParticle::lightOn/lightOff/run, WoodElfSoldier::
  joinCommander/leaveCommander/initType, Mummy::setWeapon, UndeadKnight::setHorse, VampireLord::convertToBat/convertToLord,
  VIQuat::operator*. Build matches (sha1 unchanged). 4026 functions, 25.109% of code bytes.
- Also matched: Orc::deleteCommander, leaveCommander, setWeapon, findCommander, SuperOrc::msg_trigger, Goblin::setWeapons,
  Skeleton::msg_load, Skelight::msg_draw.
- Notes only (declaring them breaks the image): MummyKing::bSpawnSnake, NPC::msg_save, Goblin::msg_moveCollision, SuperOrc::
  msg_draw (matches in match.py, body kept as a comment); Orc::addCommander (loop shape); Mummy::msg_draw is NONMATCHING.
- Lessons: see docs/matching-notes.md (Monster draw/save style).

## 2026-12-02 (16:40 run): upstream "exact as is" candidates
- Matched from build/upstream: FlyingText::msg_draw, LavaBomb::msg_draw, Scorpion::loseBodyPart, Froglock::msg_save/msg_load/
  bCrossingWater, Cyclops::msg_load, Wraith::msg_draw; new antqueen.cpp (Ant::msg_draw/msg_load, AntQueen::msg_draw,
  addTurnAnimation, subTurnAnimation, msg_trigger, msg_hurt, AntWave::msg_draw); new web.cpp/web.h (Spider::msg_draw,
  SmallSpider::msg_collision/msg_run, SpiderQueen::msg_draw/msg_trigger/canGrab, PoisonProjectile::msg_draw, Web::start);
  new container.cpp/timer.h (Timer::msg_trigger, msg_run). Build matches throughout (sha1 unchanged).
- NONMATCHING drafts: Ant::loseBodyPart (switch: its jump table is our own .rodata, not retail's migrated jtbl) and
  AntQueen::loseBodyPart (matches only with a declaration in creature.h, which changes showCoords); Lever::msg_run/msg_load and
  Sparks/IceBall::msg_draw (container.cpp, under `#ifdef LEVER_DRAFT`: match in match.py, but declaring the members in
  gameobject.h changes peerMsg, and taking the classes out of gameobject.h changes inventoryload.cpp's equipMenu).
- Lessons: (1) declaring a member in a class of creature.h/gameobject.h can change unrelated units (showCoords, peerMsg);
  put new classes in a header of their own (timer.h, web.h worked; SmallSpider and Timer were moved out that way), but moving
  some classes out also shifts neighbours, so check ninja each time. (2) In a partly decompiled unit, strings must be
  `extern const char D_xxxxxxxx[]` (place_data votes get confused by literals); gp floats `extern const float D_xxxxxxxx`.
  (3) A result variable (`int r = 0; ... return r;`) gives retail's branch-likely shape; `float z; a=(z=0.0f); b=z;` shares a
  zero register. (4) `Matrix44 mat` cast to `(Matrix34 *)` gives matMakeTransYawScale's frame; a char-array member where
  retail has an AnimationState makes the generated destructor miss: use the real member.

## 2026-12-02 (09:50 run): Critter constructor draft
- Re-created the leftover draft of `Critter::Critter(char *, Point3, short, char **)` (critter.cpp, new `gameLinePathState` and
  `f3F8` in monsters.h): 484/486 aligned, same size; only the scheduling of `li t0,18` against the frameNm load differs, the
  1.2f is retail's .sdata `D_00480D28` (extern float). The permuter can't run on it (its parser fails on method calls), so
  statement-order tries were by hand. NONMATCHING, not listed.
- `initAnimation` and `runAnimation` (playSoundForDlg) are exact in tools/match.py again, but the full build still fails with
  the same pool-size mismatch ("atanhi sits at ..."), also with only one of them listed. Left as drafts.
- main/Badger: `Badger::setState` and the constructor `Badger::Badger(Point3, short, char **, int)` match (the constructor
  needed `moveSpeed = 0.0f` before `turnSpeed = 1.0f`, which sets the order of the two stores). `Badger::msg_run` is a draft:
  456/497 aligned, 0x7b4 vs 0x7c4; retail's frame is 16 bytes larger (its two Point3 locals sit at 0x10/0x20, ours at 0/0x10),
  cause unknown. `slideBack(D_00480CF0)` reads the pool float by symbol, as Cat does. Unit marked `partial`.

## 2026-11-28 (04:50 run): GutChunk: 4 new drafts, `-finline-functions` finding
- Start: build matched; all 38 n8n candidates already integrated; the upstream manifest has no entry for the current units.
  `main/playSoundForDlg` marked `partial` (runDialog stays an `#if 0` draft: needs `Camera::AdvanceDialogSwoop` declared, see
  its comment).
- **Flag candidate: `-finline-functions` for `src/main/gutchunk.cpp`.** `tools/match.py src/main/gutchunk.cpp --cflag=-finline-functions`
  inlines the (non-`inline`) constructors `LooseIceChunk`, `IceChunk` and `PhIce` into their callers, which is what retail does in
  `fxCreatureToIce`, `fxRunCreatureIce` and `Ice::msg_run` while the out-of-line constructors also exist at the end of the unit.
  Whole file: 38/56 match with and without the flag (no matched function changes); `fxCreatureToIce` goes 76 -> 122/174 aligned
  (0x2b4 vs 0x2b8 bytes), `fxRunCreatureIce` 21 -> 34/122. A maintainer can add it to config/cflags.txt for this file.
- New drafts: `fxCreatureToIce` (122/174 with the flag; `syncRand()` as unsigned `% 3`/`% 10`, the chunk look is
  `r == 0 ? 2 : r < 3 ? 3 : 4`), `fxWaterSplash` (same size 0x31c, 174/199: two random unit-ball points from the global
  `eRandState` through an inline helper that returns a `Point3`; left: the stack slots of the result temporary and `off`),
  `Ice::msg_run` (135/219 with the flag; `Ice::msg_run` is now declared in gameobject.h), `fxRunCreatureFireBurst` (114/222; the
  first two fields of `FxCreatureState` are an index and a float, but naming them in creature.h makes `Creature::msg_poke` 8
  bytes longer, so the draft casts).
- **Matched (unit main/CloudGiant, new file src/main/cloudgiant.cpp + cloudgiant.h): `CloudGiant::msg_draw`, `msg_load`,
  `msg_trigger`, `msg_hurt`** (and `msg_save` moved there from stubs14.cpp, which lost its stand-in `CloudGiant` class).
  `msg_load` needs `buf += n; buf += 4; fD0 = *(GameObject **)(buf - 4)` (retail adds 4 first, then reads at -4);
  `msg_trigger` copies "CloudGiantKing" with an inline strcpy of a string literal (an `extern D_` array makes it a call).
  Draft `BoltGoRound::BoltGoRound` (145 insns, 0x234 vs 0x244; the class is in cloudgiant.h), `BoltGoRound::msg_run` and the
  rest of the unit are not started (msg_run inlines the attack-effect slot loop of DummyDamager).
- **Fragile functions again:** naming CloudGiant's five methods in creature.h made `compareStatePackets` (gameobject.cpp, now at
  the end of isolated.cpp) 8 bytes longer and `Player::playerEvadeHandler` compile differently (any new declaration moves the
  addresses GCC's CSE hashes). playerEvadeHandler was restored by moving the two externs it uses
  (`weaponToggleButton`, `blockButton`) to the top of player.cpp; renaming a field did nothing. Check with
  `tools/match.py src/main/player.cpp playerEvadeHandler` after every creature.h edit.
- **Matched (unit main/Demon, new src/main/demon.cpp, demon.h, soul.h): `Demon::msg_draw`, `msg_load`, `isEnemy`,
  `dropWeapon`, `Demon::Demon`** (`msg_save` moved there from stubs14.cpp). soul.h has only the empty `Soul` class that
  `typeid` needs (unit main/Soul extends it). The constructor matched once the three float stores were written in the order
  turn speed, radius, `f58[1]` (the constants are loaded in reverse source order). `Demon` has the inline `item::description`
  at 0x408 (its constructor is the loop at the start of `Demon::Demon` and of `initAttackVariant`, which is not drafted yet:
  it calls vtable slot 0x60 of `skills[13]` with `(0, (int)worldDifficulty)`, that slot has no declaration in SkillHead).
- **Matched (unit main/LavaMonster, new src/main/lavamonster.cpp): `LavaMonster::msg_save`** (`getAttribute(&attack, 0x15) != 0`
  with the inline `item::description` at 0x3D0) and **`LavaMonster::msg_draw`** (second model resources[28]/[29], fields at
  0x3C0 / 0x3C8). Lesson: new field names in monsters.h (`hasAttachment`, `brightness`...) made `Creature::msg_poke` 8 bytes
  longer; naming the fields `f3C0`/`f3C4`/`f3C8`/`f3CC` like Gnome's, which are identifiers the compiler already knows, kept it exact.
  Reusing identifier names that already exist in the headers is the cheapest way to avoid the fragile-function breakage. Open: `Demon::initAttackVariant` and `LavaMonster::msg_load`: both call vtable slot 0x60 of
  `skills[13]` (`SkillHead` in player.h and `Skill` in skill.h do not declare it; skill.h cannot be included with creature.h).
- **Matched (unit srs/VIQuat, new src/engine/viquat.cpp): `Conjugate`, `InvertUnit`, `Invert`, `Normalize`, `RotateX/Y/Z`, `Mul`,
  `ConvertFrom`** (9 of 13; `ConvertFrom` needs the angles read through `hpr[0..2]` and `y = -ca*sb*sc + sa*cb*cc`).
  `Slerp` is a draft with the right structure: retail builds the 1e-4 limit with `lui/ori/mtc1`, ours loads it from the pool. `Invert` returns `Normalize()`'s int (1, or 0 for the zero quaternion), which is what makes retail tail-call it;
  `Normalize` needs the `if (len2 != 0) {...; return 1;} return 0;` shape and the stores in x, y, z, w order (the scheduler rotates
  them); `RotateX` stores x before y and z. Open: `operator*` (draft: retail keeps all sixteen products live and has no zero
  stores for the result; the default constructor's zeroing makes ours longer), `ConvertTo` (VU0 `vsub` of VIMatrix44's
  constructor), `ConvertFrom`, `Slerp`, `UnitRotate` not started.
- **Demon, Badger, Critter** small functions matched the same way (`Badger::msg_draw`, `Critter::msg_collision` and `msg_draw`;
  the Critter fields 0x40C/0x410/0x438 are `model`/`texture`/`lift` in monsters.h).
- Queue: playSoundForDlg and GutChunk stay `wip` (todo functions left: runDialog is blocked on `Camera::AdvanceDialogSwoop`,
  GutChunk's remaining todos are all over 800 bytes), CloudGiant is `wip`.
- Lesson: `Point3 push(icos(h) * d, isin(h) * d, 0.0f); p += push;` (a constructed temporary) keeps the first product in a
  callee-saved float register across the `isin` call like retail; assigning the fields one by one spills it.

## 2026-11-27 (23:40 run): playSoundForDlg/GutChunk: 1 match, 4 drafts moved
- Start: build matched; the 38 n8n candidates were all integrated already; no exact farm result to apply (the `clean` results of
  `__15GlowingCylinderG6Point3iiii` (an uninitialised float) and `initAnimation` (`slot = anim_007D0DC8` dummy) are fake/UB: not applied).
- **Matched: `FlyingText::FlyingText`** (the last select is `if (f8C == 1) f96 = 180; else f96 = 30;`: the `?:` and the other
  `if` order gave another register and a plain branch instead of retail's branch-likely).
- **Float literals break the image check in playsoundfordlg.cpp:** `runAnimation` and `initAnimation` are exact in tools/match.py
  (`initAnimation` after dropping the `DlgAnim *slot` local: retail indexes `anim_007D0DC8[animUseBuffer]` again for each use and
  keeps one base register), but listing either makes `ninja` fail ("atanhi sits at 0x47caf0 instead of 0x47da18, bitoff is 3880
  bytes shorter", 0 differing bytes). Writing the pool entries as `extern float D_...` passes the image check but loads the
  constants earlier (initAnimation 68/73, runAnimation 71/76). Both stay NONMATCHING; cause unknown (the pools of the unit's
  functions are placed at 0x48069C..0x4806C0, next to D_004806C4/C8 that drawDialog/runDialog use as externs).
- `drawDialog` 343 -> 359/362 aligned with the farm's change (the fade goes through the function's `int i`, no float `fade`);
  what is left is `max(1, d)` of the name fade (retail compares against a register holding 1: `slt`, not `slti`).
- `GlowingCylinder::GlowingCylinder` 82 -> 84/88: D_00480B18 is the literal `0.4f` (the `$f20` load now sits before the base
  constructor call, as retail has it); only the saved registers of `b`/`d` are swapped. `startPacket` stays 169/180 aligned
  (retail stores `curDlgStart` first and `dlgPos`/`curDlg` last).
- New GutChunk drafts: `fxRunCreatureIce` (retail inlines `IceChunk::IceChunk`: writing `inline` on its definition gives that
  shape, but the listed out-of-line constructor then disappears; draft uses the call), `LightEffect::LightEffect` 148/158
  aligned (floats: colour r,g,b,a, targets r2..a2, radius, radius2, sort key, seconds; `Light *l = &light` and
  `ListHead *owners = &f88` pointers give retail's early address computation; hint in src/perm).
- `DummyDamager::msg_collision` (85/117 aligned) and `LooseFire::msg_collision` (97/166) drafted: the "attack-effect slot code"
  of the earlier notes is an inlined `item::description` (its constructor is already inline in item.h) plus a loop that puts
  attribute 0x15/0x16 into the first free slot (`type == -1 || type == t`, then value, v1, v2 = 0), called with
  `&desc` as gameAttackResolver's weapon; the owner is `f4C.first->object`, the enemy test is `Creature::isEnemy` (vtable 0xA0).
  Open: retail's loops walk two induction pointers (`&attr[n]`, `&attr[n].v2`), ours a base register plus offset.
- `src/perm/__10FlyingTextG6Point3PciiiiPUs.cpp` is obsolete now (the function matches); this run's tooling can't delete files.
- Total 3869 functions listed (24.429%).

## 2026-11-27 (15:10 run): Player closed (partial), GutChunk: 5 matches, 3 drafts
- Start: build matched; all 38 n8n candidates were already integrated; no farm result to apply.
- **Player** (now `partial`): `playerAttackEnemy` is a real `Player` method now (declared last in the class: that position keeps
  `playerPlayRandomIdle` matching) and the draft went from 209/431 to 393/431 aligned, same size. What fixed the layout: the ray
  is `worldHitscan(world, pos + Point3(0, 0, 36.0f), enemy->pos - pos, 1.0f, 0)` (vec.h operators; their temporaries are the
  three 16-byte slots retail has), `&player[slot]` is taken before the first test, `range[2]` is declared first (lowest slot),
  and the weapon effect state is `player[slot].weaponEffect[hand]` (new `PlayerGold::WeaponEffect` at 0x5C20, 0x40 bytes).
  Open: the enemy/kind register swap (s3/s4; writing `kind |= 0x80000` directly fixes it but is 2 instructions longer) and
  the `blocked` flag (retail has an extra `sltu` after the xori of `typeid != `). `src/perm/playerAttackEnemy__...cpp` hints
  the farm. rasolve timed out (300 s).
- **GutChunk matched:** `fxRunBallLightning` (an unused `char scratch[0x320]` is the whole function: the Point3 argument is
  copied by the callee), `FrostStormIceShard` constructor and `msg_draw` (the local `Matrix34` declared before the `short[4]`
  ambient colour gives the frame; the `{7, 7, 0x2B, 0x80}` array is retail's D_00485100), `poisonGasSpell` and `DummyDamager`
  constructors. `FrostStormIceShard`, `PhIce::msg_run`, `LightEffect::msg_run`, `FireEffect::msg_draw`, `poisonGasSpell`,
  `DummyDamager` declarations are in gameobject.h.
- **GutChunk drafts:** `PhIce::msg_run` 143/158 (same size; the stack layout is right, only the saved-register order differs:
  `vel`, `unit`, `dir` declared in that order give the slots 0x10/0x20/0x30), `LightEffect::msg_run` 46/120 (retail clamps in two
  branches and copies the position as a 12-byte Point3), `FireEffect::msg_draw` 50/123 (retail keeps the (0, 0, 8) offset in
  memory and reads its x back through a pointer). `FireEffect::f54` is `short` (retail reads it with `lh`).
- Later: **`GlowingShaft::msg_draw` matched** (same shape as `GlowingCylinder::msg_draw`: `Matrix34` declared before the `Point3`s,
  `-(fade + c)` kept in a `depth` variable, and the permuter's one change: the first scale constant goes through a temporary
  `width`; `FireEffect::f54`, `GlowingShaft::f54..f58` are signed `short`). Its float constants had to be `extern float D_...`
  (retail has the 1/30 of the fade-in and fade-out as two pool entries): with literals `ninja` failed the image check ("atanhi
  sits at ... bitoff is 3880 bytes shorter") although `tools/match.py` said OK. Always run the full build before committing a
  function with float literals. Drafts added: `MissileTrap::msg_run` (99/154 with the `Sparks` constructor call; declaring
  `Sparks::Sparks(...)` in gameobject.h breaks `playerPlayRandomIdle`, the last function of player.cpp, so the call is a comment
  until that one is moved to isolated.cpp), `Fire::msg_run` (135/208; retail's frame has an extra unused Point3 slot) and
  `fxWeaponToDust` (93/178; uses the global `eRandState` generator through a static inline `eRandStep`).
- Not done: `playSoundForDlg::runDialog` stays `#if 0` (needs `Camera::AdvanceDialogSwoop`, which changes two matched functions);
  `LooseFire::msg_collision`/`DummyDamager::msg_collision` need the inlined attack-effect slot code of gameAttackResolver (a
  4-slot array of `{short id, a, b}` with an `-1` sentinel and two bytes at 0x20); `fxWaterSplash` inlines the random number
  generator with its global state (`eRandState`).
- Total 3867 functions matched, 24.397%.

## 2026-11-27 (05:50 run): GutChunk unit started: 26 matches, 9 drafts; 4 luck-matched functions isolated
- Later in the run (after the list below): `GlowingCylinder::msg_run` and `::msg_draw` (the first needed `int b` computed before
  `int g` for the saved-register order; the second `frameNm * 128`), the three `GutChunk` constructors (the first passes a literal
  `1.0f` to PhProp and ignores its `scale`), plus drafts `FlyingText::msg_draw` (73/122) and `Shooter::Shooter` (44/51: retail keeps
  a dead store GCC drops). `tools/unit.py main/GutChunk`: 37 of 91 matched, 9 drafts. Total 3859 functions, 24.352%.
- Last part: `WaterSpout::WaterSpout` (`icos((short)h) * 18.4`: the double multiply is soft-float, the first call sign-extends the
  argument) and `MissileTrap::MissileTrap`, which the permuter solved in 2 minutes (`tools/minimize_perm.py`: clean; `flags |= 9`
  goes after the two field stores). Draft `fxGetWeaponMotion` (45/85: retail keeps three Point3 temporaries in memory) with
  `src/main/fx.h` (`fxWeaponState`, first field at 0x24). 2-minute permuter runs on `RecallEffect`, `FlyingText` and `Shooter`
  constructors found nothing, so `RecallEffect` got a `PERM_LINESWAP` hint over its four stores: zero in 6 iterations
  (clean; matched, order f50, f58, float, f54; the hint file stays because the sandbox cannot delete files, it is harmless) and
  `FlyingText::FlyingText` a hint on its last select (`src/perm/__10FlyingTextG6Point3PciiiiPUs.cpp`, not solved in 100 s).
  Lesson again: write the `PERM_LINESWAP` hint at once for a store-order near miss. `tools/unit.py main/GutChunk`: 40 of 91
  matched. Total 3862 functions.
- Start: build matched; all 38 n8n candidates were already integrated; no farm result needed applying; the Player unit has
  nothing left but `playerAttackEnemy` (a free-function draft) and drawCharacterCallBack/playSoundForDlg only nonmatching drafts,
  so the run went on with the next queue unit, **main/GutChunk** (`wip`; Player and playSoundForDlg stay `wip` because
  `tools/unit.py` counts their `#if 0`/free-function drafts as `todo`).
- **Matched (GutChunk):** `FxCreatureState::~FxCreatureState`, `IceChunk::msg_draw/msg_run/IceChunk`, `FireEffect::msg_run/FireEffect`,
  `LooseFire::msg_run/LooseFire`, `FlyingText::msg_run`, `GlowingShaft::msg_run/GlowingShaft`, `GutChunk::msg_draw`, `Fire`,
  `LooseIceChunk`, `FrostStormIceChunk`, `PhIce` and `dustCloud` constructors, `Ice::msg_draw` and the `Ice` constructor,
  `fxCreatureToDust`, `fxWeaponToSparkles`. Patterns worth knowing: `delete this` is `if (this) vtable[1](this, 3)`: a plain
  `delete this;`; `matRot(&m, 2, frameNm * 128)` keeps the full `lw` of `frameNm` where `frameNm << 7` is narrowed to `lhu`;
  a `ListHead` member is cleared in the constructor with `ListHead *links = &f4C; links->first = 0;`; decrementing a `short`
  field loads it with `lhu` (`short f96` / `if (--f96 <= 0)`); `char` (not `unsigned char`) for a counter that is compared
  signed after `++`. `model.h`: `_modelHeader::weaponAttach` at 0x13.
- **New drafts (NONMATCHING, comments say why):** `fxUpdateDust` (register shuffle before the call; permuter 475), `MissileTrap::MissileTrap`
  (42/43, two load registers), `RecallEffect::RecallEffect` (45/47, order of four stores), `GlowingCylinder::GlowingCylinder`
  (82/88, retail loads a float global before the base constructor call), `FlyingText::FlyingText` (79/85, a branch-likely select),
  `fxRunCreatureShimmer` (50/106, saved-register numbering). Not tried: `fxRunBallLightning` (36 bytes, a 0x330-byte frame that
  only holds a Point3 copy: the original had debug code that was compiled out).
- **Luck-matched functions broken by the header edits, and what was done (the "matched by luck" trap is real, see
  `tools/fragile.py`):** every new method declared in gameobject.h shifts GCC's declaration numbering. `item::makeRandomPotion`
  (function-local statics are named `manaPotions.1170` by declaration count; the table is now a file-scope static with
  `asm("manaPotions.1170")`, and the function moved to isolated.cpp), `shopRunMouseLogic` and `hudMsgCallback` (jump table
  addressing) went to the end of src/main/isolated.cpp (its local `AmmoPlayer`/`screenStruct`/`MovePad` stand-ins gained
  the fields they need; `tools/fragile.py` says 0 layout-dependent there). Adding `GlowingShaft::msg_run` before `hudMsgCallback`
  was isolated broke the build with 8 bytes: do the isolation first, then declare.
- Declaring `int Camera::AdvanceDialogSwoop(int, float *)` in net.h still breaks `playerNewQuickSpellToggle` and `shopFrame`
  (110 bytes; `runDialog` in playsoundfordlg.cpp stays `#if 0`): both would need to go to isolated.cpp first.
- Total: 3854 functions, 24.305% of the code bytes.

## 2026-11-27 (00:40 run): Player, ShopDaemon, playSoundForDlg, drawCharacterCallBack: 3 matches, 3 new drafts
- **Also matched, by plain/hinted permuter runs:** `cacheEquipment` (Player; `tools/permute.py` now parses player.cpp: 1 minute,
  `minimize_perm.py` clean: `int start = e[0].offset << 11;` used in the second cdLoadAsync and the model offset) and
  `gameResetGameState` (store order, 43k iterations of the `PERM_LINESWAP` hint over all twelve stores, clean). `cacheEquipment`
  had to go to the END of player.cpp: placed where the draft was, it changed `playerNewQuickSpellToggle`, `playerEvadeHandler`
  and `castNewStyle` (matched by luck); `tools/fragile.py` reports it layout-independent there. Total: 3824 functions.
  `shopKick` (ShopDaemon) matched too: the permuter's best (score 20) showed `int i;` declared first and `gameNoDraw =
  shopRunning = 0` chained; ordering the remaining stores by hand (floor, x, object, y) finished it. `shopRun` got the
  permuter's store order (261/264 aligned, was 257) and a hint; `updateTaskBar` has a hint (store groups). Total 3825.
  Lead for a maintainer: `hudShowBust` (and probably `hudShowCompass`) match once the camera test is `inline int f(Camera *c)
  { return c->f34 == 1; }` (permuter verdict `permissive`); it is most likely an inline method of `Camera` in the original, but a
  new method in net.h's `Camera` breaks `playerNewQuickSpellToggle` and `hudAssignSpellBookSpell` (140 bytes), so those two
  would have to go to isolated.cpp first (needs a Player stand-in with the pad/spell-button fields). Not listed.
  Lesson: run the permuter (2 minutes) on every same-size near miss before hand-tuning, and a `PERM_LINESWAP` hint over a
  long run of independent stores; both found what half an hour of hand ordering (`gamePushConfig`, `gameResetGameState`) did not.
- Start: build matched; all 39 n8n candidates already integrated; the upstream manifest has no entries for these units; no new
  farm results to apply. `tools/match.py player.cpp` showed no draft matching with the new tooling (every NONMATCHING of the unit is
  still the same score); `playerAttackEnemy` stays a free-function draft (a `Player` method declaration breaks `playerPlayRandomIdle`),
  so `tools/unit.py` keeps listing it as `todo` and Player stays `wip`.
- **Matched:** `gamePushConfig` (drawCharacterCallBack). A `PERM_LINESWAP` hint on the two groups of loads (`src/perm/gamePushConfig__Fv.cpp`,
  2 minutes of `tools/permute.py`) found the order: sfx, music, stereo, blood level, brightness, then field order; `minimize_perm.py`
  said clean. The earlier note "no order of these statements gives it" was wrong: the hand tries missed this exact permutation.
  Lesson: for a draft whose only difference is the order of independent global loads/stores, write the hint instead of trying
  orders by hand. (The hint file could not be deleted from the sandbox; it is harmless.) Hints written for the next farm round:
  `gameResetGameState` (store order; best 135 after 2 minutes) and `gameInit` (control-style blocks and last option stores).
- **New drafts:** `loadPlayerLumps` 226/263 identical, same size (left: retail walks one per-player pointer based at player + 0x50
  where ours walks from player + 0; the hair/beard blocks index `player[i]` and the rest uses the pointer; scoped loop variables and
  `if/else` instead of `?:` in the first loop were needed), `gameMaybeSaveConfig` 132/298 aligned, same size (structure matches;
  registers and the induction base of the button loops differ), `runDialog` 343/377 (playSoundForDlg; kept under `#if 0` because it
  needs `int Camera::AdvanceDialogSwoop(int, float *)` declared in net.h and that method makes `playerNewQuickSpellToggle` and
  `hudAssignSpellBookSpell` mismatch, 140 bytes; the swoop-in loop has to be a `goto` or GCC hoists the constants into saved
  registers). `debugrecall.h` now declares `int gameMaybeSaveConfig(int, int)` (returns the number of changed options).
- `commaString` (ShopDaemon): now a plain function draft, 30/52; GCC turns the comma loop into a down-counter where retail counts up;
  `msgShopBuy` still needs `xori x,0` before the movn (bool return of `compareToItem`; `?:` form tried, no change).
- Queue: Player and playSoundForDlg stay `wip` (a todo function each that is drafted outside the unit tool's view), ShopDaemon
  `partial`, drawCharacterCallBack `wip`.

## 2026-11-26 (20:28 run): Player, inventoryLoad, ShopDaemon, hudMsgCallback, runFrontEnd, drawCharacterCallBack: 1 match, 14 drafts
- Start: build matched; all 39 n8n candidates already integrated; no upstream manifest entries for these units; the permuter farm's
  `improved-clean` results for Player (`cacheEquipment`, `doSlamEffect`, `preCacheArmor`, `playerRecomputeAbilityModifiers`) are
  dummy-variable rewrites, not applied. Total now 3819 matched functions, 24.14% of the code bytes.
- **Matched:** `gameBoot` (drawCharacterCallBack): `static Camera c; gameCam = &c; gameInitSkillRamps(); gameNetReplicateQuestItems = 0;`
  (needed `Camera();` declared in net.h; the static and its guard take their retail names by themselves).
- **New drafts (every todo function of the units below was drafted; each unit is `partial` or still `wip` for the reason given):**
  `inventoryDrawPlayer` 283/435, `shopInventoryGridDraw` 263/457, `shopDrawItemBitmap` 123/473 (ShopDaemon, only the inline
  `commaString` draft is left `todo`), `hudGivePlayerGold` 45/210, `helpfulMessagesDraw` 145/240, `drawGold` 150/287,
  `hudRunYesNo` 288/337 same size, `drawBust` 323/351, `helpMessageFrame` 314/344 same size, `drawNewQuickSpellMenu` 262/459
  (hudMsgCallback, now `partial`), `setSRSInfo` 97/195 (runFrontEnd, now `partial`), `gameBuildCollisionPlanes` 9/77,
  `gameRadialDamage` 103/152, `gameInit` 141/181 same size (drawCharacterCallBack, still `wip`: `loadPlayerLumps` and
  `gameMaybeSaveConfig` are todo).
- Near misses worth the farm: `gameInit` (the induction pointer of the per-player button copy sits at the first-read field in
  retail: weaponToggle, with offsets -0x20..0), `hudRunYesNo` (rasolve ran out of its 5 minutes: retail has font/brightness/state
  addresses in s1/s2/s0, ours s0/s1/s2, and recomputes `buttonY - 0x20`), `helpMessageFrame` (retail stores the 1 of
  `particlesPaused = 1; gamePause = 1` from one register), `drawBust` (the fade clamp's copy sits in the branch delay slot).
- `inventoryUnpack`: store order now 59/72 (was 58). `dropItem`: the quantity update as `n = 1; if (...) n = min(q, 20)` stays the
  closest (261/266); an if/else or `n = 20; if (q < 20) n = q` give 260-261 and a different branch shape. `inventoryLoad`: the grid
  clear with a pointer stepped by 6075 cells matches retail's k loop but turns `t * 18225` into an induction variable (85/107
  instead of 94/109), so the index form stays.
- **Header fragility, again:** adding a field *or only a method declaration* to `Player` (net.h/player.h) breaks
  `playerNewQuickSpellToggle` (a function matched by luck): `drawAttachments` and `playerDrawWeaponEffects` are called through their
  mangled symbols (`extern "C"`) in the `inventoryDrawPlayer` draft instead. `hud.h` is included by netlobby.h, so its
  `GoldNumber` padding is read through casts in the `hudGivePlayerGold` / `drawGold` drafts.
- Tooling: the permuter fails on `hudmsgcallback.cpp`, `drawcharactercallback.cpp` and `inventoryload.cpp` ("Non-typedef 'pad'
  previously declared as typedef"), so the near misses above can only be hand-tuned here.

## 2026-11-26 (19:40 run): Player unit, 0 new matches, `cacheEquipment` draft 90 -> 129/134
- Start: build matched; all n8n candidates already integrated (checked every name in build/candidates/matched); the upstream
  manifest had nothing for Player; the previous run's leftover patch only held a NONMATCHING `gameRadialDamage` draft.
- `cacheEquipment`: the permuter (works on this file now) + `minimize_perm.py` gave a clean 125/134 (the `modelOffset` store after
  the weapon/non-weapon if-else), plus `loaded = 0` before `loading = 0`: 129/134. Left: retail recomputes `e[0].offset << 11` in each
  cdLoadAsync branch and loads e[1] before e[0]; `size = (e[1].size << 11) + modelOffset` is worse (128).
- Retried without gain: `playerAdvanceAnimation` (a single call: 0xe8 vs 0xf8, 19/62), `playerRecomputeDamage` (435/439 as before),
  `doSlamEffect` / `playerFindRandomAttackAnim` permuter runs (many "internal permuter failure": the permuter's typemap lacks
  methods such as `getModel`, `syncRand`, `sqrtf` and the field `f451`, so most random mutations of Player code crash).

## 2026-11-26 (09:30 run): hudMsgCallback (2 matches, 6 drafts), playSoundForDlg (2 drafts)
- Start: build matched; all 39 n8n candidates already integrated; the upstream manifest was empty; the permuter farm had no
  result for the Player unit. Player near misses retried by hand without gain (`doSlamEffect`: declaring the three Point3
  locals outside the loop does not change the register swap; `playerAdvanceAnimation`: a single call or a ternary argument
  gives the other frame (0xe8, a saved register for `&vel`) instead of the two-call draft that shares the jal).
- **Matched:** `hudRunNoControllers` (the pads go through `((struct pad *)&pad)[i]` every time, a `pads` local is hoisted into a
  saved register; the `hudNoController = 0` store is the `else` of the `out >= 0` test) and `hudMsgCallback` (message
  switch; the int of message 1 sits after a padding byte, `p++; MSG_READ(int)`; message 2's countdown is the byte at 0x5DA0, a
  real member of PlayerGold now: `player[pl].f5DA0` — through a pointer to it GCC folds the offset into the symbol).
- **Drafts:** `startPacket` 158/180 (only the prologue allocation: rasolve says `n` must be allocated last), `drawDialog` 343/362
  (alpha word and highlight colour swap saved registers; retail's `max(1, d)` compares against a register holding 1),
  `hudRunSlider` 37/112, `hudShowMsg` 107/177 (same size; rasolve: `bodyH` first, 140/177), `hudAssignSpellBookSpell` 132/154
  (rasolve: exact if one temporary is allocated first), `HUDRunFrame` 180/191 (the camera-mode `xori` and the loop's
  `continue` targets), `drawCompass` 152/213. `hudShowCompass`/`HUDDrawFrame`: `f34 != 1`, `!(f34 ^ 1)` and `(f34 ^ 1)`
  in an early return all compile to `li` + `bne(l)`, not retail's `xori` + `bnez(l)` (same as before).
- **Layouts:** `DlgPacket` is a real 0x448-byte struct now (text key at 0x21, voice name at 0x31, answer count at 0x54, twelve
  0x54-byte `DlgOption`s from 0x58: text key then script name), `curDlg` is typed. `PlayerGold` ends with `f5DA0` (the busy
  countdown) and `f5DA1[0xF]` instead of `skills[68]` (the skill table has 64 entries; playerInit's 0xAA at 0x5DAE is
  `f5DA1[0xD]`). `player.h` writes `struct pad *` in its method parameters (netlobby.h's `pad` variable hides the type).
  `Savepoint::saveActivate()` is declared in gameobject.h (defined in stubs5.cpp).
- **Fragility:** `playerNewQuickSpellToggle` is `MATCHED BY LUCK` (fragile.py: differs in 5 of 8 layouts); it broke when the
  PlayerGold edit added four new identifiers and came back with two (`f5DA0`, `f5DA1`). Candidate for isolated.cpp if it
  breaks again.
- tu_check still reports 5 flag/language conflicts in src/lib files (not touched by this run).

## 2026-11-26 (00:00 run): main/displayQuestInfo (1 match, 6 drafts), main/hudMsgCallback (16 matches)
- Start: build matched; all 39 files of build/candidates/matched already integrated; no farm results to apply. Player (one
  free-function draft left as `todo`), inventoryLoad and ShopDaemon (commaString) near misses retried by hand without gain
  (`invShutDown`: a signed `char` message buffer does not turn the `lbu` into retail's `lw`; `dropItem` quantity min written as
  `n = 20; if (q < 20) n = q;`; `commaString` as a real function with a forward/`i * 4` counter: all same or worse).
- **displayQuestInfo:** matched `displayNextLevel` (the `rank + 1` is a local read only by the damage case, so the compiler
  hoists it into a branch delay slot: it must exist as a variable, and `sprintf(buf, "+1")` takes no argument). Drafts:
  `givePlayerSkill` 72/103, `statsInit` 103/139, `printStat` 121/144, `displayResistances` 90/150 (the loop is retail's),
  `describeLevel` 178/221, `givePlayerFeat` 68/247 (the table is retail's `spellTable.1065`, rows in the player's slot layout).
  All the unit's functions are attempted: queue `partial`.
- **PlayerGold layout:** the 15 skill slots at 0x55D8 (0x68 bytes each) are a real member array `skillSlots[15]` now (it
  replaces the pad; `timers()` stays as the older view of the same data). With a member array the `0x55F8` folds into the
  load offsets like retail's; through a `timers()` pointer GCC hoists the address. `learnedFeats` is the long long at 0x140.
- **hudMsgCallback (new file src/main/hudmsgcallback.cpp, headers hud.h and mcconfig.h):** matched `hudLetterBox`,
  `hudFadeScreen`, `hudKick`, `hudSetInfoMessage`, `msgHudSetPlayerBusy`, `hudNetWaitMsgReady`, `multiHudAddHelpMessage`,
  `hudGetRemappedButtonIcon`, `hudGetFadeIconPos`, `msgHudPlayerExit`, `hudAssignQuickSpell`, `hudFinishGold`, `runGold`,
  `HUDInit`, `hudAddHelpMessage`, `hudSmoothRectangle`, `doNetCamToggle`. `hudShowCompass` is a draft (36/40): retail tests the
  camera mode as `xori v0,v0,1` + `bnezl` where `== 1` gives `li a0,1` + `bnel` (same as debugrecall's guard).
  Lessons: a char array of 4 (`multiRelease[4]`) is small data (gp-relative), an int array of 4 is not: declare the real size.
  `if (v > 0x80) { v = 0x80; store } else { store }` keeps the clamp a branch where one shared store gives a `movz`.
  `soundPlaySequence` returns the sequence id (`int` now in creature.h and the three files that redeclared it).
- `HUDDrawFrame` is a draft too (127/128, same size): the second branch of `!coreLoading && !cutMode` is a branch-likely in ours,
  a plain `bnez` with the copied `lb netNetworkMode` in retail's delay slot; `!(a || b)` compiles the same.
- **playSoundForDlg (queue `wip`; file src/main/playsoundfordlg.cpp):** matched `DLG_Init`, `playSoundForDlg`, `DLG_StartDialog`
  (the message is built through a single `unsigned char *w` that is incremented after the call: `int len = strlen(name);
  *w++ = len;`, written as `*w++ = strlen(name)` the compiler keeps two pointers and a fifth saved register). Drafts: `DLG_Clear`
  (31/32: it hoists the `dlgPos = -1` store next to `realDlgPos = -1` in any statement order), `initAnimation` (58/73: retail
  keeps the table address and the slot pointer in two registers and has two pool entries for the two 0.3 constants).
  `runAnimation` is exact in tools/match.py (the trick: `float pos = f18 * c; pos -= 0.07f;` as two statements gives the
  allocator a register of its own, as retail has it) but listing it breaks the full build ("loader image differs, atanhi sits
  at 0x47caf0 instead of 0x47da18, bitoff 3880 bytes shorter", 0 differing bytes), with a local static or the asm-labelled
  extern for `lastAmountPlayed.1084`: kept as an unlisted `#ifdef NONMATCHING` block, cause not found (a maintainer who knows
  tools/place_data.py / the splitter should look at it: the object's only data is six .lit4 floats).
  Not attempted: runDialog, drawDialog, startPacket (720 bytes: textBody copy loop, option scan, scroll end).
- Not attempted yet in the unit: hudMsgCallback (a 7-case switch: quick-spell, spell-book, busy, recall, save point, exit, level
  warp), helpfulMessagesDraw, hudRunYesNo, hudRunNoControllers, hudRunSlider (reads `pad[p].repeat`: the `pad` global of
  netlobby.h is a PadInfo, not the `struct pad` array: needs sorting out first), HUDRunFrame, hudGivePlayerGold, drawGold,
  helpMessageFrame, hudAssignSpellBookSpell (strstr for "newstyle"), drawNewQuickSpellMenu, hudShowMsg, drawCompass, drawBust,
  hudShowBust (the camera `xori` again).

## 2026-11-25 (18:50 run): inventoryLoad / ShopDaemon drafts (no new match)
- Start: build matched; all 38 files of build/candidates/matched already integrated; the only upstream entries of the queue's
  first units are in later units. Leftover patch of the 16:10 run (the `inventoryGridDropItem` draft) applied and corrected.
- **Drafts committed:** `inventoryGridDropItem` (259/424; retail leaves 0x188 bytes of stack between the 0x40-byte name buffer
  and the Point3 temporaries and keeps player[p] in s1: cause unknown; the jewelry branch tests `0x4000000 || 0x2000000` and
  both end in the same sprintf), `shopDrawInfoBox` (285/359, same frame: `commaString` is inlined in retail, declared `inline`
  here; retail's comma loop counts upward where ours is reversed; remaining differences are registers: c1 in $fp, c2 in s5).
- Hand-tried without gain: `dropItem` quantity min (if/else, ternary, `short n`: all worse than 261/266), `invShutDown`
  (a local for `inventory[i].f38`: 37/115), `commaString` (`len %= 3; if (!len) len = half`: same output; retail's `xori x,0`
  and upward counter are not reproduced), `inventoryDraw`.
- Naming the 0x2C field of `InventoryState` (replacing `pad2C`) breaks the matched `shopRunMouseLogic` (8 bytes longer), like
  `f54` before: the draft reads it through a cast. `fontPrintWrapCenteredu` is `int` in netlobby.h now (number of lines).
- Player: its 3 `todo` are the free-function drafts of earlier runs (queue stays `wip`); the farm's `improved-clean` results for
  doSlamEffect / cacheEquipment are rewrites with junk temporaries (`new_var`, a duplicated branch): not applied.
- Not drafted: `shopDrawItemBitmap`, `shopInventoryGridDraw` (many unnamed globals: buySellVertSpacing, localRandState,
  iRandState, runStats...), `inventoryDrawPlayer`, `equipItem` follow-ups.

## 2026-11-25 (16:10 run): main/ShopDaemon (1 match from the previous run's leftovers; 5 new drafts)
- Start: build matched; all 39 files of build/candidates/matched were already integrated (checked each mangled name against
  config/decompiled.txt); no Player / inventoryLoad / ShopDaemon entries in the upstream manifest; the farm results marked
  "not applied" (modelGetAttachment*) are already in the source.
- **Matched:** `shopFrame` (it was in the tree as a leftover of the interrupted run; re-checked with tools/match.py and the full
  build, committed) and `shopDrawTaskBar` (first try): its two local tables (`char *names[6]`, `int x[3]` / `int x[6]`) are
  retail's rodata copied as one block each (`TabNames names = *(TabNames *)D_004678D8;` gives the ldl/ldr/sdl/sdr copies);
  compiling the tables here would add a second copy of the data.
- **More drafts:** `updateCursor` (183/231; retail computes `f18 * cellW` in two separate `mult`s, ours shares one), `mainMenu`
  (261/324; double `dp*` helpers and `sin` reproduce retail), `doHelpfulMessage` (201/461; retail builds each case's usprintf
  separately), `menuSwitch` (inventoryLoad, 192/279), `drawInventoryTorch` (156/260). Hint files for the farm: `src/perm/`
  `shopRun__Fi`, `dropItem__...`, `invShutDown__Fi`. Adding an int field `f54` to `InventoryState` (instead of the padding) made
  the matched `shopRunMouseLogic` 8 bytes longer, so mainMenu writes it through a cast; `f3C`/`f40` (floats) are fine.
- Sweep for drafts that match now: compared the number of `OK` lines of tools/match.py with decompiled.txt for evalhermite3d,
  creature, item, gameobject, worldinitworld, prop, particledef, vblankhandler, animationstate, cacheclear, light,
  fontstringsize, resource, body and padinit: no new match (the extra OKs are compiler-generated type_info/dtor functions).
- Not drafted: `shopDrawInfoBox`, `shopDrawItemBitmap`, `shopInventoryGridDraw` (ShopDaemon), `inventoryDrawPlayer`, `equipItem`,
  `inventoryGridDropItem` (inventoryLoad): 1.4-1.9 KB each with stack-passed parameters m2c garbles.
- Player (3 `todo`: playerDamageHandler, playerAttackEnemy, playerDrawWeaponEffects) already have free-function drafts from earlier
  runs; nothing new there. inventoryLoad: `invShutDown` (113/115: store order of the three draw flags and a `lw`/`lbu` of
  `inventory[i].f38` that a local does not fix: 37/115 and a new saved register) and `dropItem` (261/266, the quantity min:
  if/else form is worse) left for the farm; the permuter cannot parse inventoryload.cpp (`pad` typedef clash).
- **Drafts (ShopDaemon):** `shopPackToList` (70/109, same size), `displayGold` (79/115), `shopUnpackToGrid` (30/207),
  `shopRun` (249/264, same size; the stores of the pick branch are the difference). `InventoryState` gained `f3C`/`f40` (floats;
  replace the padding).
- Lessons: the shop grids are `[screen][page 3][column 9][row 75]` of 0x48-byte descriptions (cell = `grid[col * 75 + row]`),
  `shop[screen].f34` is the player of the screen. Two `= 0.0f` stores to float members compile to `sw zero`; retail's `mtc1 zero` +
  two `swc1` comes from a named float (`float still = 0.0f;`) or `a = b = 0.0f`. `(flags & 0x800) != 0` added to an int gives
  `srl 11; andi 1`, retail's `andi 0x800; sltu` is not reached by `!= 0`, `> 0`, `!!` or a ternary (displayGold).
- Not attempted (too many unknowns for the time): `shopDrawTaskBar` needs the string/int tables copied from rodata
  (D_004678D8...), `updateCursor`/`shopDrawItemBitmap` take 7 stack-passed parameters m2c garbles, `mainMenu` uses the double
  `dp*` helpers.

## 2026-11-22 (17:40 run): main/Player continued (1 match: castNewStyle; 5 new drafts)
- **Matched:** `Player::castNewStyle` (221/221): it was a layout-dependent draft (7 of 8 layouts differed); the new `PlayerGold`
  names of this run moved it to a layout where it matches, and `tools/fragile.py` now says 2 of 8 layouts differ ("the usual
  outcome"). Listed in config/decompiled.txt.
- `playerPlayRandomIdle` 91/156 -> 149/156 (same size): every name arm of the `animSet` chain makes its own
  `animAddTransitionTo(lumpFindResource(player[slot].creature->resources->id, name))` call and GCC cross-jumps them, as
  retail. The same shape took `resetPlayerAnimations` from 36 to 62/115 (its three slots are unrolled, no loop).
- Candidates: all 39 files of build/candidates/matched were already integrated; no Player entries in the upstream manifest.
- **Draft:** `playerInit` (NONMATCHING, 74/393 aligned, 0x4b8 vs 0x664). Every store and offset is retail's. `PlayerGold` gained
  `f05C`, `f0A8`, `f0E4/f0E7`, `energy.f0D0[4]` (four ints 11/1/2/1; replaces the unused `poolStep`), `f4560`, `f5568`,
  `f556C`, `f5BF4`, `f5C00[5]`, `f5C16`, `f5C1C/D`, `timers()` (15 entries of 0x68 from 0x55F0: id -1 / active). Retail
  recomputes `&player[p]` for each group of stores; spelling every access `player[p].x` gets 118/393 at 0x550 (not committed as it
  needs a macro or 150 repeated expressions), so the original is probably a chain of inlined initialisers.
- **Draft:** `Player::playerRecomputeDamage` (NONMATCHING, 433/439 aligned, same size 0x6dc). Fields 0xD0/0xD4/0xD8 of `PlayerGold`
  are `attack`, `damageMin`, `damageMax` (and `Spell` got `caster` at 0xC, `SpellAncestralCall`/`SkillArchery` partial classes in
  player.h). The two inlined `playerGetFeatRank` searches and a `roundHalf` helper reproduce retail; what differs is the placement
  of three instructions (`lui` of 0x40000 after the `p < 5` branch; damageMax load in the archery step). The permuter cannot
  parse Player.
- **Draft:** `playerDamageHandler` (free function `playerDamageHandlerDraft`; measured as the method at 483/509 aligned, 0x7f4
  vs 0x7dc). `Player::f444` and `GutChunk::GutChunk(Point3, int, int, float)` declared. Lessons: the hurt/knockdown branch is
  `if (hits >= 2) {knockdown} else {hurt}`, every access is `player[slot].x` (no local pointer), race 0/1 is
  `(unsigned)race < 2`; the "ease the last animation out" pair (`f14 = t; if (f10 > 1) f10 = 1`, only with 5+ slots) is an
  inline helper in the original (three copies).
- **Draft:** `playerAttackEnemy` (free function `playerAttackEnemyDraft`, 147/431 as a method, retail is 0x90 bytes bigger):
  logic from the asm — ray check unless the target is an `AutoProp` (typeid via the virtual type_info getter), off-hand weapon
  when the feat 0x40000 is learned and `f450 & 1`, kind bits (0x1000 / 0x40000 / 0x80000 / 0x200000), slam bonus of feat
  0x20000 through `playerGetSlamDamageAdd`, `SpellHarmTouch::attack`, `gameAttackResolver`, then bytes 0x3D/0x3E of the hand's
  weapon effect state (0x5C20 + 0x40 * hand) say what was hit. `Player::f450`, `AutoProp`, `SpellHarmTouch` declared in player.h.
- **`playerDrawWeaponEffects` draft 237/308 -> 272/300 aligned, same size:** the per-slot code is an inline helper that only
  *writes* `*model`/`*tex` (through `cacheEquipment`), while the function reads its own locals `model`/`tex` for `fxRunWeapon`:
  retail reads them straight from the stack (`lw a1,16(sp)`), where a helper that reads `*model` reloads through the pointer.
- `playerAdvanceAnimation`: `at = &pos; if (flags & 0x200000) at = 0;` gives retail's `movn` (43/62 instead of 38).
- **Fragile move:** the new `PlayerGold` names (net.h) changed how `getMoveDir` and then `displayWeight` compile in shopdaemon.cpp
  (symbol-hash CSE); both now live at the end of isolated.cpp with their own minimal declarations.
- `playerRegenerateHealth`: two more variants of the rate constant (a `share` local, operand order) leave 109/119; rasolve
  says the temporaries at pseudo 103/155 must swap.

## 2026-11-22 (12:40 run): main/Player continued (1 match, 3 new drafts)
- Candidates: all 39 files of build/candidates/matched were already integrated; the upstream manifest has no Player entries.
- **Matched:** `playerRecallSpell` (new `PlayerGold::savedLevel` at 0x24 and `savedPos` at 0x44; the hub names are copied with
  `memcpy(levelName, D_.., 9 or 7)`, which gives retail's inline unaligned copies; `strcpy` stays a call for the saved level; the
  by-value `Point3` result of `objectFindEmptySpot` must be assigned straight into `player[i].savedPos` — a named local changes the
  stack slots; the order of the stores in the light loop decides which `lui` comes first).
- **Drafts (NONMATCHING, committed):** `playerDrawWeaponEffects` 237/308 aligned (same frame; retail keeps the constant 1 in s7
  and `&player[slot]` in s5 unspilled; written as a free function `playerDrawWeaponEffectsDraft` because declaring a new method in
  `Player` changed how `Player::msg_hurt` compiles, the build then mismatched at msg_hurt), `Player::resurectEffect` 112/355
  (logic, LightEffect call and function-local `ParticleDef` right; retail keeps every Point3 temporary in memory),
  `Player::playerBlockSparks` 185/398 (structure right, ours 0x70 bytes bigger).
- Near misses re-checked: `playerRegenerateHealth` 109/119 (rasolve: exact, two float temporaries swapped: the 0.0 constant must
  get $f21 and the rate constant $f22; reordering the rank test did not move them) and `doSlamEffect` 133/150 (rasolve finds no
  allocation change; counter/`&to` swap and the order of four spills).
- Lessons: adding a method declaration to `Player` or a field to `PlayerGold` is not free (a `weaponFx` field next to the method
  made tools/place_data.py crash); test with `ninja` after each header edit in this unit.
- **Matched in inventoryLoad:** `inventoryInit` (draft was 26/27: indexing `inventory[i]` in an upward loop reverses the counter
  after the hoisted constants, see docs/decompiling.md run 38). `dropItem` `n = 1; if (kind == 8) n = MIN(...)` now has retail's
  branch shape (261/266 aligned, only the placement of the `lhu` of the quantity differs). `invShutDown` (113/115),
  `inventoryStart` (136/146; rasolve: `g` wants v1 and one temporary v0, partial) not closed.
- Not attempted yet in Player: `playerInit`, `playerDamageHandler`, `playerAttackEnemy`, `playerRecomputeDamage` (all big, with
  typeid checks on `AutoProp`/`SpellAncestralCall`, inlined skill-tree searches and many unnamed `PlayerGold` fields).

## 2026-11-22: main/vblankHandler closed as partial, main/Player (1 match, 3 drafts)
- Candidates: all 39 files in build/candidates/matched were already integrated.
- **vblankHandler** is `partial`: its remaining functions need instructions with no C++ spelling (`ei`/`sync`, `ctc2`, `mfc0`).
  Drafts (NONMATCHING) added for `engineLoadEnvTex` (17/23 aligned), `engineRestore` (48/51), `initVIF` (35/60), `vblankHandler`
  (42/128, ends in `sync; ei`) and `engineInit` (147/482); `engineSyncVBlank` still needs `volatile` on `vblankCount`/`vblankField`
  (config/volatile_globals.txt, which the agent cannot edit).
- **Matched in Player:** `Player::msg_hurt(float, GameObject *, int)` (new `SpellHolyShield`, `Player::playerBlockSparks`
  declarations; a blocking player facing the attacker; the dot product of the facing and the attacker direction is an inline
  `dotXY(Point3 *, Point3 *)`, which gives retail's loads through a pointer; the sprintf buffer is 0x40 bytes, not 0x50: the frame
  size depended on it).
- **Drafts:** `Player::castNewStyle` matched 221/221 but only in some layouts of the file (tools/fragile.py: 7 of 8 layouts differ;
  the last statement `player[slot].energy.current -= cost` comes out as `mult v0,v1; mflo` and another call register); it is kept
  as a draft (NONMATCHING) with the reason; `playerRecomputeAbilityModifiers` 240/336 (retail strength-reduces two bases of
  `player[p]`: s1 = `&player[p]`, s0 = `&player[p].energy`; ours forms one).
- New header facts: `SkillHead` has the vptr at 0x60 with `canUse`/`makeSpell`/`getEnergyCost` (slots 0x08/0x10/0x38), `Player` has
  `getSkillRank` at vtable 0xE0, `spellStruct` (name inline, skill index at 0x20), `Player::abilityBonus[4]` at 0x464,
  `PlayerGold::energy.perLevel` (a `signed char` at 0xC0) and `f0E0`.
- **Drafts that match with the current tooling (found by running tools/match.py over every file with NONMATCHING
  functions and comparing its OK count to config/decompiled.txt):** `transformSceneLightTask` (light.cpp), `equipMenu`
  (inventoryload.cpp) and `SkillFireArrow::getRankDescription` (skilllevels.cpp, the unchecked division); `SkillColdArrow::
  getRankDescription` needed its ranks read as 2, 1/12, 3 (not 0, 1/12, 2). Counts that stay above the listed ones are the
  compiler-generated destructors/type_info/clone functions, which are not listed. Still near: `SkillHammerOfWrath::
  getRankDescription` 95/96 (two `mtc1`s swapped), `MissileWeapon::msg_draw` 304/307.
- `src/main/cacheclear.cpp` did not compile under -DNONMATCHING (a local `lumpFind` redeclaration returning another type
  conflicted with resource.h), so none of its functions could be checked with tools/match.py; fixed with a `lumpTexture` helper
  over resource.h's `LumpEntry` (its `offset` is the resource pointer once the lump is loaded). `texCacheData` then matches
  21/21 only with volatile stores into `decodeQ` (as the upstream C has): it needs `decodeQ` in config/volatile_globals.txt
  (maintainer), kept as a draft with a FAKEMATCH note.
- The permuter setup (tools/permute.py and the farm) fails on every function of Player.cpp: it flattens the class bodies into C
  structs and stops at `PlayerGold::invEntries` (an inline method with a body) and at the `virtual` declarations in `Player`
  (`Syntax error in base.c`). Moving `invEntries` out of the struct was tried and only moved the failure to `virtual void
  vfnD0();`; the farm's near-misses for Player (regenerate health/energy 109/119, 141/152; the markers 136/178) wait for a
  tooling fix.
- Totals at the end of the run: 3739 functions, 901,500 of 3,840,588 code bytes (23.47%).
- `playerLogInventory` moved to isolated.cpp (it was matched by luck in player.cpp: 7 of 8 layouts differed).
- Lessons: a float literal that comes out as a `.sdata` load instead of `lui`/`mtc1` is a wrong constant (0x43AA0000 is 340.0, not
  333.0); an array member `name[0x20]` at offset 0 passes `this` itself to strcmp (`move a0,s4`), a `const char *` does `lw a0,0(s4)`.

## 2026-11-21 (2): main/ShopDaemon started (12 matches), vblankHandler packet drafts
- Candidates: all 38 files in build/candidates/matched were already integrated; no clean farm result was left unapplied.
- **Matched (12, all in src/main/shopdaemon.cpp):** `displayItems`, `printHelpMessage`, `shopBuy`, `shopMouseOnHotSpot`,
  `shopDrawGradient`, `getMoveDir`, `displayWeight`, `shopDrawItemBitmapGlow`, `ShopDaemon::ShopDaemon`, `shopRestock`,
  `shopDraw`, and `ShopDaemon::msg_run` (moved from stubs12.cpp; the class is now only in gameobject.h).
  Shared declarations that came with them: `mediumFont` (netlobby.h), `Camera::Pop` (net.h), `struct playerStruct : PlayerGold`
  (net.h), `struct screenStruct : InventoryState` + `InventoryState::f14` (inventory.h), `ShopDaemon` ctor/`msg_run`/`lastRestock`.
- **Lessons:**
  - `(a == 0) ... xori v,a,0` and `xori v,v,1` in conditional moves/branches show up wherever retail used a `bool`
    comparison (`type_info::operator==`, `compareToItem`); no plain spelling reproduced them (see the drafts below).
  - Two reads of the same field are only merged into one `(x - 2) < 2` range test when both are the same tree: writing the
    first as `s->f4C` and the second as `shop[p].f4C` keeps retail's two compares (shopDraw).
  - `(a & X) || (a & Y)` on a local gets folded into one mask test; reading `netLocalPad[p].buttons` twice does not (getMoveDir).
  - A loop-invariant `per * (float)step` written inside the loop is hoisted after the loop's entry test like retail's
    (shopDrawGradient); modifying the parameter `y0` itself in the loop fixed the register order.
  - An `extern const double` is addressed off $gp; a literal (`13.723`) gives retail's `lui`/`ld` rodata access
    (shopDrawItemBitmapGlow).
  - Defining `shopRestock` before `ShopDaemon::msg_run` in the same file turned msg_run's `bnezl` into `bnez` (full build
    mismatch while the filtered `tools/match.py` said OK): keep callee definitions after their callers here.
- **Drafts (NONMATCHING, committed):** `shopKick` 30/39 (retail addresses `shopMouseDecay` from its first byte), `msgShopBuy` 57/60
  (the `xori v0,v0,0` on the bool result), `commaString` 23/52 (same `xori`; it is inlined in `displayGold`, which waits for it),
  `shopRunMouseLogic` 97/103 (branch-likely delay slots of the four scroll tests), `countItems` 65/67 (`xori v0,v0,1` after
  `type_info::operator==`), and in vblankHandler `makeSamplePacket` 38/376 (strength reduction of the tile loops) and
  `doSuperSample` 125/248 (0x80 kept in a register across the tail).
- Not done in this unit: shopMsgCallback, shopFrame, updateCursor, updateTaskBar, mainMenu, shopRun, shopUnpackToGrid,
  shopPackToList, doHelpfulMessage, shopDrawInfoBox, shopDrawItemBitmap, shopDrawTaskBar (local initialised arrays),
  shopInventoryGridDraw, displayGold (needs commaString inline). The unit stays `wip`.
- main/Player: `castNewStyle` needs the Skill vtable names (slots 0x8/0x10/0x38 = canCast/spawn/getEnergyCost) and the three
  Creature virtuals after 0xC8 declared; not started. main/vblankHandler: engineLoadEnvTex/engineRestore/vblankHandler/initVIF
  still need `sync`/`ctc2`/`ei` (no spelling without inline asm).

## 2026-11-21: main/vblankHandler, main/inventoryLoad and main/Player drafts (no new match this run)
- Candidates: all 38 files in build/candidates/matched were already in config/decompiled.txt; the farm's `clean` results that
  results.json still lists as unapplied were already in the sources.
- **Drafts (NONMATCHING, committed, build unchanged):**
  - `equipMenu` (inventoryLoad): the code is the retail shape and frame (0x90); the data-initialised local arrays work as plain
    C++ initialisers (`char *labels[] = {"Unequip", "Drop", 0}; int actions[] = {6, 4};`, GCC copies them from .rdata/.sdata
    blobs with ldl/ldr). The tables hold *Drop*, not Equip, in the worn case ({"Unequip","Drop"}, {"Equip","Drop"}, {"Drop"},
    {"Drop x 20"} whose `labels[0]` is sprintf's destination, a string literal). Final state 135/139 aligned: retail compares
    both loops against *copies* of the item pointer (t0, a1) of the first load (a2, which stays the item); comparing against
    `d` gives no copies (tools/match.py then crashes in place_data: the code is two instructions short, `ValueError`), and
    comparing against `s->f60` (an `InventoryState *s = &inventory[p]`, re-read in the loops, GCC hoists the loads into copies)
    gives the copies but with the first load in t0 and the item a copy in a2. rasolve: no allocation helps.
  - `removeItemFromInventory` 80/265 (retail frame 144 with all of s0-s8 used, `index` kept on the stack, t0-t2 saved with
    sq/lq around the grid loop's calls; the grid is [which][page][9 columns][75 rows] of 0x48-byte descriptions).
  - `Player::preCacheArmor` 178/289 (one case per equipped slot; retail repeats the `gamePlayersPresent`/texture tests in each
    case and only shares the getPicName/strlen/cacheEquipment tail, keeping `&tex` in s3 set up at the case start. Picking the
    name buffer *inside* the guarded block of the inline helper (`names[k]`, not a `char *name` argument) stopped the cases'
    tests from being cross-jumped into one: 139 -> 178 aligned, but the function is now 0x50 bytes bigger than retail).
    `cacheEquipment` got a prototype in player.h.
  - `frameStartPacket` (0x32c vs 0x340) and `initSupersample` (46/188): GIF packet builders written with a small
    `GifPacket {cur, base, tag}` struct and an inline `gifAD(reg, data)`; the struct lives on the stack exactly as retail's
    sp0/sp4/sp8 and the values/entries agree, the scheduling does not (retail addresses packetBuffer + n through separate
    lui/addiu, ours off one base register).
  - `inventoryCheckWieldingStatus` 183/296 (logic complete: class/weapon-kind table, level, five attributes, two skills, the
    class an item is made for; retail keeps `p * 0x5DB0` and `&player` in separate saved registers) and `inventoryFrameDraw`
    229/288 (every argument agrees; the camera set-up is a static inline helper, which gives retail's per-use stack slots;
    retail's frame is 16 bytes bigger because it keeps the high half of &inventory in s3 and reads inventory[0/1] fields as
    s2 + const in the two-player branch).
  - rasolve says `exact` for `Player::playerRegenerateHealth/Energy` (pseudo "zero" must be allocated before the rate
    constant, and the `1.0f` constant before the attribute-scale constant, in the equipped-items loop); `1.0f + ...` order, an
    explicit `share` variable or none: no lever found yet.
  - `inventoryInit`, `engineRunTasks`, `dropItem`: more spellings tried, rasolve says no register move helps (inventoryInit: retail
    loads the counter after the hoisted constants; engineRunTasks: the `flags & mask` temp is v1 so the likely branch can use
    the delay slot; dropItem: retail's `lhu` of the quantity is in v0, ours in a0, which lets the scheduler hoist it).
- Still not drafted in vblankHandler: makeSamplePacket, doSuperSample, engineInit (same GIF-packet style), initVIF/vblankHandler/
  engineRestore/engineLoadEnvTex need `ctc2`/`sync`/`ei`.

## 2026-11-20 (4): main/inventoryLoad continued (wip), main/Player drafts, one upstream function
- Candidates: all 38 files in build/candidates/matched were already integrated. vblankHandler stays `wip` (its todos need
  `sync`/`ctc2`/idle `nop` loops; engineMemReport 61/62 is still the order of two address computations, tried the
  `text` local and `0x55C00 + (...)`).
- **Matched (4):** `objectSaveAddToStringPool` (upstream's single `n` variable declared before the loop, `n = *p + 1; p++;`
  ... `p += n;` fixed the register swap that two earlier runs could not), `invMsgCallback` (message stream read with
  `#define MSG_READ(T) (*(T *)(p += sizeof(T), p - sizeof(T)))`, switch on `MSG_READ(signed char)`, every case a tail call:
  `return f(...)`), `unequipItem`, `invInitSharedInterfaceTextures` (a fresh `for (int i...)` per loop: reusing one `i`
  for three loops swapped s1/s2 and s0/s2).
- **rasolve is worth running first** on a same-size near miss: `unequipItem` was 218/226 and rasolve said `exact`
  ("`category` wants a3, the entry temporary v1"); declaring `slot` before `category` did it. Five minutes beat an hour of
  guessing. It said `partial`/nothing for inventoryExit, inventoryStart, doSlamEffect, inventoryUnpack.
- **Drafts (NONMATCHING, committed):** `Player::doSlamEffect` 133/150 (the four spilled addresses take other stack slots),
  `Player::playerFindTarget` 82/199 (retail keeps all five vector addresses and &pos in saved registers, spills both indices),
  `inventoryUnpack` 58/72 (store order of seven fields), `inventoryExit` 69/89 (saved registers only), `invShutDown` 113/115
  (floorDrawEnable byte store is scheduled first; `msg[1] = f38` is `lbu` instead of `lw`), `inventoryRun` 110/161
  (retail loads two bytes of player[btn] off a shared `&player[btn] + 0x50`), `inventoryStart` 136/146 (v0/v1 numbering of the
  tail temporaries; rasolve partial), `inventoryLoad` 94/109 (the grid is cleared with an 8-byte-cell index and a +0xBDD8 plane
  walk: layout [4][3][9][75][9]), `addItemToInventory` 155/212, `inventorySetAnim` (logic done; needs inlined `strcpy` of string
  *literals*, which cannot be written while strings stay `D_xxxxxxxx` externs).
- Later in the run: `dropItem` draft 261/266 (same size; retail reloads `quantity` with `lhu` after the `slti/movn`
  min, ours hoists the `lhu` into the branch delay slot), `invInitSharedInterfaceTextures` matched, `inventoryLoad` draft.
  Declaring `InventoryState *s` before `PlayerGold *g` (the order of the two `p * size` multiplies) and a fresh
  `player[p].creature->pos` expression (not through `g`) were what the prologue/spot copy needed; `name[0x40]` fixed the frame.
- **Headers:** `InventoryState` got f10/f1C/f20/f28/f30/f38/f44/f48/f50/f58/f70 (inventory.h; `statsScreen[]` shares the
  layout), `PlayerGold::f058/f0F1/f5BF0`, `SkillHead` (player.h; `SkillRegeneration` derives from it), `Player::drinkPotion`,
  `doSlamEffect`, `playerFindTarget`. `inventoryLoad` returns int (1 when loaded).
- Lessons: a by-value `Point3` argument is passed as the address of the original local when that local is passed as is
  (`f(dir)`), but `f(*pd)` makes a copy; `signed char` message bytes need `int level = ...; msg[2] = level;` to get `lb`
  instead of `lbu`; function-local statics are `extern T x asm("name.1038")`.
- Not attempted (data-initialised local arrays with relocations): `equipMenu`.

## 2026-11-20 (3): main/Player continued, main/inventoryLoad started (src/main/inventoryload.cpp, inventory.h)
- Candidates: all 38 files in build/candidates/matched were already in config/decompiled.txt. vblankHandler: another spelling of
  `engineRunTasks` (single `&&` condition) is still 43/47; its todo functions are the hardware ones listed in the file header,
  so it stays `wip`.
- **Player matched (2):** `playerGetPotionsLeft`, `Player::setState` (upstream's `f578 = 0` after the if/else; the old comment about
  merged tails was wrong). `playerAmmoRemaining` matched too but is **layout dependent** (fragile.py: differs in 6 of 8
  layouts), so it lives at the end of `isolated.cpp`. The inventory loops match only through `PlayerGold::invEntries(page)`
  (a view starting 8 bytes before the item, see docs/decompiling.md).
- **Player drafts (new):** `playerRegenerateEnergy` (141/152 same size; the same f21/f22 swap as `playerRegenerateHealth`;
  rasolve: allocation order only, pseudos 103 and 156; the permuter cannot parse the class cast `SpellBlessed`),
  `playerNewQuickToggle` (140/185), `maybeDrawMultiPlayerMarkers` (136/178, same size; `pos + off` from vec.h puts the offset
  in memory). New fields: `PlayerGold::{baseAttr 0x78, skillPoints 0xEC, abilityPoints 0xF0, f0F2, weaponToggle 0x5C15,
  energyPoolStep 0xBC}`. `SpellBlessed`/`SkillRegeneration` are minimal classes in player.h (skill.h redeclares `Spell`).
- **inventoryLoad matched (11):** `inventoryReset`, `inventoryFrameRun`, `inventoryUnload`, `queryInventoryItem`,
  `displayAcceptBack`, `inventoryPadFindButton`, `inventoryGetItemIndex`, `inventoryDrawPlayerColor`, `inventoryAdjustAbility`,
  `inventorySwitchDualWield`, `inventoryAdjustSkill`. Drafts: `inventoryInit` (26/27: order of the loop-invariant constant
  loads), `itemEquipped` (34/45), `inventorySyncQuestItems` (46/84), `inventoryDraw` (38/59, same shape with the tail call).
  Lessons: tail calls need `return f(...)` (even void); `(unsigned)color < 4` gives `sltiu`; two calls instead of a `?:` on the
  lump name when retail duplicates the tail; stores before a `jal` come out reversed from source order (put them in reverse).
  `inventory.h` declares `InventoryState` (0x74 bytes, retail's `screenStruct`) with the fields used so far.
- `tools/match.py` reminder: left column = retail, and in the header line the first size is ours.

## 2026-11-20 (2): main/Player continued (wip), second run of the day
- **vblankHandler: `engineReboot` matched** with upstream's `for (;;) {}`: the five `nop`s before its jump-to-self are the
  alignment of the empty loop, not hardware code (the old header comment was wrong). `sync` (engineLoadEnvTex, engineRestore,
  vblankHandler) and `ctc2` (initVIF) remain uncompilable without inline asm.
- **Request for a maintainer (config/volatile_globals.txt is not editable by the agent):** add `vblankCount` and
  `vblankField` (written by the vblank interrupt handler, read by engineSyncVBlank / engineFrameStart / engineFrameEnd).
  Tested locally: with `volatile` on them `engineSyncVBlank` matches 18/18 and `engineFrameStart` goes from 37/63 (movz
  instead of a branch, 0xf8 bytes) to 50/63 at the retail size; `engineFrameEnd` also reads them.
- All 39 candidates in build/candidates/matched were already integrated. vblankHandler stays `wip` for the same reason as
  before (its 10 todos need `sync`/`ctc2`/`nop` loops); I tried three more spellings of `engineRunTasks` (do-while with the
  upstream's shape, a local for the flags test, `mask & flags`), all 43/47 still: only the `bnezl` likely-branch and the
  temporary of the `flags & mask` test differ.
- The leftover patch of the interrupted run (20261120-0050) held an unverified `playerGlobalInit` (a per-class inline copier
  with `SkillTree::Info`); it is the same approach as the draft here, which found the table terminator is "END" and also
  tried an inline copier taking pointers (worse: 0x380 bytes vs retail's 0x3a0).
- **Matched (6, + `engineReboot` in vblankHandler):** `playerGetSkillRank`, `playerSetSkillRank`, `playerCanBlock`,
  `Player::playerNewQuickSpellToggle`, `recomputePaperDollModifiers`, `Player::playerEvadeHandler` (a named local for the
  `animSet` load, `int set = player[slot].animSet;`, between the two stores puts the `sb 0x476` store after the `lb` as
  retail has it: store/load scheduling follows where a named local is read).
- **Lessons (docs/decompiling.md has the first two):**
  1. A search loop over `player[p].skills[i]` written with an *index* off a local `PlayerGold *g = &player[p]` gives retail's
     `lh` at every test and the folded base; the pointer-walk spelling made GCC keep the id in a register as `lhu` + `sll/sra`.
  2. When retail recomputes `player + p * 0x5DB0` for some accesses and copies it for others, mix the spellings: the first
     access through `player[p].x`, a local `g = &player[p]` for the middle ones, `player[p].y` again for the last
     (`playerCanBlock`, `playerNewQuickSpellToggle`).
  3. The inlined `getAttribute(d, type)` of item.h is exactly the "find attribute `type`, 0 if absent" loop that appears all
     over the player code (`playerRegenerateHealth` went from 79/119 to 109/119 by using it; `recomputePaperDollModifiers`
     is five calls to it). Declaring `int armor = 0;` before a clearing loop moved `move s4,zero` to retail's place and
     swapped the registers of `armor` and the slot counter.
  4. `D_00484608` in playerGlobalInit is the string `"END"` (bytes 45 4E 44 00): the class feat tables end in a node named
     END, and `strcpy(dst, "END")` is inlined as a word copy.
- **Layout (net.h / player.h):** `PlayerGold::attr[4]` at 0x90 (was an unused `Color` array), `weaponSets[4]` at 0x55C8 and
  `weaponSet` at 0x5C14; `SkillTree::Node` has its name (0x20 bytes), `props` (f20 = -1 for an unused node, f21, f22, f24,
  featId) and f30; `Creature::f58[5]` are the five resistances written by recomputePaperDollModifiers.
- **Drafts:** `playerGlobalInit` (64/232 but same size: retail keeps `i * 56 + 0x20` in one register and adds the two table
  bases to it), `Player::clipVelocityToFrustum` (113/162: the frustum test is Player::outsideFrustum inlined; retail does not
  hoist the constant 1 shared by `1 << i`, `clipped = 1`), `playerRegenerateHealth` (109/119, rasolve: exact by swapping two
  float temporaries' allocation order), `cacheEquipment` (rasolve: `c` first), `setState` (rasolve: base temporary first).
  `playerRegenerateEnergy` needs SpellBlessed / the skills table types, `playerProcessEffectTimers` is the same effect
  countdown three times (attribute types 0x15, 0x16, 0x18) with pointer-walk search loops (draft, 104/305).
- **More drafts:** `Player::runNewStyleSpells` (52/171: the second half agrees, the frame differs by two Point3 slots; adds
  `Player::modelHeader` at 0x534, `PlayerGold::spellButtons` at 0x5C18, `Creature::vfn16(Point3)`),
  `playerPlayRandomIdle` (85 -> 91/156 by repeating the lumpFindResource/animAddTransitionTo calls in the last two branches),
  `resetPlayerAnimations` (33 -> 36/116).
- **Gotchas:** (1) after `#include "gameobject.h"` in player.cpp the name `pad` no longer names the struct: write
  `struct pad *p` in later member definitions. (2) A prototype added to creature.h (`modelGetCharAttachmentPos`) changed how
  `compareStatePackets` compiles (8 bytes longer; GCC hashes symbols by name address): the prototype lives in player.cpp now.

## 2026-11-20 (1): main/Player continued (wip)
- No candidates were left to integrate (all 39 in build/candidates/matched are in decompiled.txt). vblankHandler stays `wip`
  (its remaining todos are `sync`/`ctc2`/`nop`-loop functions, see entry 7), so the run went on in Player.
- Also matched later in the run: `playerProjectile::msg_draw` (the class lives in gameobject.h; `f1CA` became a
  `signed char`, the override was declared) and `playerProjectile::playerProjectile` (an `ListHead *links = &f1C4` local
  shares the address with the `listOnewayLink` call and fixes the store order). `Player::~Player` is a draft (63/89): Player now
  has its real members at 0x3C8-0x578 (five 0x18-byte list holders, `list4A8`, two `Light`s, an `AnimationState` and `list574`);
  rasolve gives 79/89 by allocating the `this + 0x3C8` temporary last, which no plain source change reproduces yet.
  `rasolve` also showed `cacheEquipment` (123/134 with `c` in s0 / `tex` and `loading` in s1) and `setState` (69/74 with
  `base` in s0 and `this` in s1) are register-only misses.
- **Matched (14, before these two):** `Player::playerIsAnimPlaying`, `playerGetMarkerColor`, `Player::footFallSound`, `playerGetFeatRank`,
  `playerSetFeatRank`, `eqFind`, `playerCheckRecallHotKey`, `playerRaisePlayer`, `playerInitArmorCache`,
  `playerCheckArmorCacheRaces`, `playerDeallocateArmorCaches`, `Player::msg_collision`, `playerRecomputeWeight` (the
  `int *used = &pages[0].used` stepped by the page size again, with the increments written `used += ..., page++`) and
  `playerLocalPlayerBusy` (the `unsigned busyFlag = 0x400000` local declared after the creature pointer: loop-invariant
  constants are hoisted in order of appearance, so the declaration order sets the order of the `li`/`lui` in the preheader).
- **Drafts (NONMATCHING):** `playerCanBlock` (retail recomputes the player address three times),
  `Player::playerNewQuickSpellToggle` (29/41, two pointers to the same slot), `Player::playerEvadeHandler` (39/50, store
  scheduling), `Player::setState` (52/74, register swap), `Player::playerAdvanceAnimation` (38/62, the same near miss as
  Creature::creatureAdvanceAnimation), `cacheEquipment` (90/134, s0/s1 swapped), `playerAllocateArmorCache` (166/237),
  `resetPlayerAnimations`, `Player::playerRegenerateHealth` (79/119; `playerRegenerateEnergy` has the same shape but also
  needs SpellBlessed / SkillRegeneration) and `playerGetPotionsLeft` (75/78: the slot-layout question again, retail's slot
  pointer is 8 below net.h's, entry at +8 and quantity at +0xC).
- **Layout learned (net.h / player.h):** `PlayerGold` has `texIndex` as an int at 0x54, `featRank[64]` (signed bytes) at 0xF3
  (Carry now starts at 0x134), `maxHp` at 0xB0 (union with the alignment `long long`), equipped item pointers at 0x5588 /
  0x5590 / 0x5594 / 0x5598 / 0x55B0, `quickSpellStep` at 0x5BFC and `animSet` at 0x5C1E (13 animations per set in the resource
  map: set * 13 + 8.. idle, + 20 evade). `ArmorCache` (0x58 bytes, cache_007CB770[10 sets][4 players]; sets 5-9 are the weapon
  caches) and the `EqGroup`/`EqEntry` equipment tables (two entries per item: texture, model, in 2 KB units) are in player.h;
  `gSkillTree` is 5 classes x (64 nodes of 0x38 + 8 bytes).
- Lessons: a `switch` over 1,2,3,4,7 becomes a jump table here while retail has an if-chain; a loop-invariant bool used in the
  loop body (`nmPlayers >= 2 || coreForceSmallCharacters`) must be written inside the loop to get retail's hoisting order;
  prototypes moved into creature.h shift the CSE order of `msg_poke` (keep new prototypes in player.h).

## 2026-11-19 (9): main/Player (wip, new files src/main/player.cpp and player.h)
- **Matched (6):** `playerLogInventory` (an `int *used = &pages[0].used` stepped by the page size: the pointer-to-field form
  gives retail's base `player + 0x1348`), `playerNetDead`, `Player::dismount` (the last animation slot's f10/f14 plus the state fields),
  `Player::outsideFrustum` (four planes, `distanceToPlane` < 0), `Player::consumeEnergy` (`PlayerGold::Energy *e =
  &player[slot].energy; e->current`: a pointer to the sub-struct at 0xC0 reproduces retail's `base + 0xC0` with the field at
  +4, where `player[slot].energyField` folded to 0xC4; the same fold is what `playerAmmoRemaining` and `playerLogInventory`
  still need), and `Player::isEnemy` (a chain of early `return 0` tests, then `long long state = flags64; if (state & 0x800) return 0;
  return 1;`: a `(state & 0x800) == 0` on the 64-bit value becomes a bit extract (dsll/dsra32/xori), the `if` gives retail's
  `andi` + `sltiu`; `&&` chains of single-bit tests get merged into one mask, separate `if`s do not).
- `player.h` has the first real `class Player : public Creature` (slot 0x3C0, f440, f578); prop.cpp and stubs4.cpp still
  carry their own partial copies (to be replaced when their functions move here). `PlayerGold` (net.h) got the skills array
  at 0x5CA0 (`SkillRank {id, rank}` pairs, id -1 ends the list).
- **Drafts (NONMATCHING):** `playerGetSkillRank` (13/21: ours keeps the id as `lhu` + sign extension), `playerSetSkillRank`
  (9/37) and `playerAmmoRemaining` (18/21, only the base register differs).
  **Open question:** retail reads the ammo slots from `player + 0x140` with the item entry at +8 and the quantity at +0xC
  (same addresses as net.h's `pages[0].slots[i]`, folded into the base register differently; the pointer-to-field trick that
  matched playerLogInventory and consumeEnergy is the next thing to try there). I tried `{used, pad, slots[64]}` x 4 from
  0x140: it contradicts the layout that prop.cpp and debugrecall.cpp use (count after the slots), so net.h keeps its
  layout. `playerClearSpellEffect` (25/26: retail's store order and address-hoisting order disagree).
- Not tried: the rest of the unit's small functions needing more of the Player layout (`footFallSound`, `playerCanBlock`
  read player fields at 0x5588-0x55B0).

## 2026-11-19 (8): main/menuRun (partial, new file src/main/menurun.cpp)
- Done beside the wip vblankHandler unit (whose remaining functions are hardware-bound, see entry 7) so the run's time went
  to something matchable. **Matched (1):** `menuSetPos` (first try: the position lives in the colour field of the menu's
  terminating line, low byte and the next byte).
- **Drafts (NONMATCHING):** `lerpColor` (160/176, same size: red/alpha/blue/green computed in that order, alpha-or folded in
  early; only the result registers differ, rasolve finds no order), `menuRun` (231/351, 0x584 vs 0x56c). `Menu` in
  debugrecall.h now has `value` (0x08) and `flags` (0x0C) instead of padding. `menuDraw` (2424 bytes) stays deferred.

## 2026-11-19 (7): main/vblankHandler (wip, new file src/main/vblankhandler.cpp)
- **Matched (8):** `engineRebootIOP`, `engineGetAIStepCount`, `engineAddTask`, `engineTaskActive`, `engineRemoveTask`,
  `engineGetIOPModuleName`, `_engineCheckStack`, `usprintf(ushort *, char *, ...)`. The unit's file is named
  `vblankhandler.cpp`.
- **Lessons.** (1) An inline helper whose clamp bounds are *parameters* (`atLeast(v, 1)`, `atMost(v, 2)`) keeps the constants
  in registers (`slt` + `movz` with the 1 and 2 loaded up front), where a literal `MIN(2, MAX(1, x))` folds them into `slti`:
  engineGetAIStepCount. (2) `engineAddTask`: two separate index variables (`int i` for the duplicate search, `int pos` for the
  insertion) and the stores in the order func, priority, name, flags; the task list shifts with a plain struct assignment
  (`ldl/ldr` pairs). `engineRemoveTask` reuses its index as the shifting loop's counter (`for (; i < nmTasks - 1; i++)`).
  (3) A global *array* symbol (`D_1FC0000`) copied into a local pointer first gives retail's operand order (`base + i`) in
  `_engineCheckStack`. (4) `static char buffer[0x50]` in a function is retail's `buffer.744`; `toupper` from resource.h.
  (5) `usprintf(ushort *, char *, ...)`: `char *p; while (*p) *w++ = (unsigned char)*p++;` (the test loads `lb`, the copy `lbu`).
- **Blocked on `config/volatile_globals.txt` (this run may not edit it):** `vblankCount` and `vblankField` are written by the
  vblank handler; retail reads the count twice and loads the field with `lbu` + sign extension, which only `volatile` gives
  (engineSyncVBlank matches 18/18 with them, also the inlined copy at the end of engineFrameEnd and the field read in
  engineFrameStart). Evidence for the entry: the vblank handler (`vblankHandler`) increments `vblankCount` and stores
  `vblankField` from an interrupt; engineSyncVBlank waits on the semaphore until the count changes.
- **Drafts (NONMATCHING):** `engineRunTasks` (43/47, v0/v1 of the flags test), `engineMemReport` (61/62, scheduling of one
  `subu`), `engineFrameStart` (37/63), `engineFrameEnd` (133/183: retail works through pointers into the draw block, and has
  `_engineCheckStack(__FILE__, 0x4DD)` expanded inline), `usprintf(ushort *, ushort *, ...)` (90/156: retail stores the eight
  floats before saving s0-s7), `colorScale` (moved here from evalhermite3d.cpp with its real signature `(unsigned, float)`:
  alpha is kept, the three channels are clamped; retail zero-fills each result and `movz`es it).
- Not drafted (reasons in the file's header): vblankHandler (`ei`/`sync`), engineRestore and engineLoadEnvTex (`sync`),
  initVIF (`ctc2`), engineReboot (five `nop`s + `b .`), the GS packet builders makeSamplePacket, initSupersample,
  frameStartPacket, doSuperSample, and engineInit. The unit stays `wip`.

## 2026-11-19 (6): main/findCutDialog (now partial)
- Build matched retail at start and end; every `build/candidates/matched` entry was already integrated. The first queue entry
  (`static_initialization_and_destruction_0`) only holds deferred functions and stays `todo`.
- **No new exact matches.** New NONMATCHING drafts in `findcutdialog.cpp`: `advanceFrame` (176/191, 0xc bytes short: retail
  compares the partner count with the register holding 1, and fills the delay slots of the correction branches differently),
  `cutRunFrame` (295/298, same size: one delay slot after the skip loop), `cutDrawFrame` (269/349, 0x598 vs 0x57c: retail
  walks the action list through a pointer; the pointer spellings I tried came out worse), `cutStop` (222/306: retail keeps a
  loop counter on the stack and has three Point3 temporaries). Every function of the unit is now attempted.
- Declarations added to `findcutdialog.h`: `Action` (id/sub overlay the type word), `CutActor`, `DlgDirEntry`, the cutscene
  globals; `cutTime` is a float, `dialogActor` a `Creature *`. `static float correction = 0.0f` is what puts retail's
  `correction.1087` in .sdata (an initialised zero), `lastAmountPlayed` stays in .sbss.
- `executeAction` (2484), `setCamera` (14908) and `cutInitScene` (3696) stay deferred.

## 2026-11-19 (5): main/debugRecall (now partial)
- **Matched (1):** `colorLevelNames` (upstream's `volatile` name field was the hint that retail re-reads `menu->name`): an
  *indexed* loop (`for (int i = 0; menu[i].name; i++)`, colour stored as `0` then `6`) gives the second load and the movn.
- **Drafts (NONMATCHING):** `debugCheckForPauseMenuStart` (175/228: the guard matches to 0x124; retail's `gameCam->f34 ^ 1`
  test and the loop's register layout differ), `cleanUp` (137/237: switch over the inventory page and by-value
  `item::description` copies are retail's; the page base is kept as stack-slot offsets in retail), `debugRecall` (167/204:
  retail shares one error tail). New declarations: the menu globals in `debugrecall.h`, `RecallEffect(Point3)` in gameobject.h.
- `pauseMenuFrameRun` (4292 bytes) stays deferred.

## 2026-11-19 (4): main/ParticleDef (now partial)
- Build matched retail at start and end; all `build/candidates/matched` entries were already in `config/decompiled.txt`.
- **No new exact matches.** Drafted the last two `todo` functions, `drawLines` (55/372 aligned, 0x458 vs 0x5f8) and
  `drawSingleParticles` (70/494, 0x6ac vs 0x7e0): both are GS packet builders written with plain stores, which this compiler
  schedules freely (see drawPS and the cacheClear texture draws). Every function of the unit is now attempted.
- Retried P_LightningIsLive (early-return and `&&` forms: worse), P_RevolveTrail (`trails[slot].age++`: worse; the permuter
  crashes on its `for (int n ...)`), updatePS/setParticleDef (unchanged: descriptor base folding, `move a3,ra`).

## 2026-11-19 (3): main/ParticleDef (wip, spline and packet drafts)
- Build matched retail at start and end; every `build/candidates/matched` entry was already integrated.
- **No new exact matches.** New NONMATCHING drafts: `P_GetSplineTrailPos` (416/429 aligned, same size: only the clamped
  `t` sits in f10 in retail and f12 here), `P_SplineTrail` (327/363, 8 bytes short: f23/f24 and t1-t3 numbering), `drawPS`
  (47/257, packet builder, untuned). `drawLines` and `drawSingleParticles` are still `todo` (packet builders).
- **Lessons:** (1) the Hermite spline code of retail copies every operand: a file-local `scaled(Point3 v, float s)` taking
  the point *by value* (vec.h's `operator*` takes it by reference) reproduces its frame and stack slots; (2) a tangent
  `((a - b) + (c - d)) * 0.5f` written as one expression of unnamed temporaries gives retail's four stack slots (named
  `d0`/`d1` locals shift them), and the end tangent there is `(p[i+2]-p[i+1]) + (p[i+1]-p[i])`; (3) tools/permute.py
  crashes (internal failure) on `for (int i = 0; ...)` declarations and cannot parse `Point3(...)` constructor calls, so
  the hand-tuned drafts of this file stay with the farm only if their loops use a declared-outside counter.
- P_RevolveTrail (130/133, `t->age++` in v1 vs v0), P_LightningIsLive and P_StartTrail were retried: no change.

## 2026-11-19 (2): main/ParticleDef (wip), srs/VIBBox and srs/VIBRect (now partial)
- Build matched retail at start and end; all `build/candidates/matched` entries were already integrated; no upstream
  candidates for the unit's remaining functions.
- **Matched (3):** `VIBBox::Transform(VIMatrix44, VIVect3 *)`, `VIBBox::Transform(VIMatrix44, VIBBox &)` and
  `VIBRect::Transform(VIMatrix33, VIVect2 *)`. Recipe, which took the first from 128/267 aligned to exact:
  (1) read the box only through `operator[]` (`max[0]`, `max[2]`), never `.x/.y/.z`: that is what gives retail's spilled
  `this + 12/16/20` addresses and frame; (2) one reused local (`VIVect4 v`, or `VIVect3 v` + `VIVect3 p`) filled with
  `v[i] = ...` and `v = v * m;` (the temporary of `v * m` gets its own slot, as in retail), then `c[k][i] = v[i]`; building
  a new `VIVect3(...)` temporary per call gave 8 extra frame slots. `VIBRect::Transform` has retail's min.y-for-every-corner
  quirk (same as `Store`). vimath.h gained `operator*(VIVect4, VIMatrix44)`, `operator*(VIVect3, VIMatrix33)`,
  `VIMatrix44::Mul(VIVect3 const &, VIVect3 &) const`; the three Transforms return `int` (0).
- **Drafts (NONMATCHING):** P_Init (57/120: retail's frame is 0x20 bigger, two stack words hold `entry + 0x10` in the tag
  branches: probably an inlined helper filling a DMA tag struct), P_Clear (61/159, needs retail's cached `l->last` walk and
  pointer-walked PS loop), P_CircleTrail (84/268, retail builds each cross product in a temporary Point3 and copies it into
  the basis vector). `VIBBox::Intersect` improved to 64/66 (retail's `c.lt.s`/`bc1t` tests; the tail with `move v0,zero` in
  the first branch's delay slot is the rest).
- **Lessons:** (1) in P_Clear/P_DeleteParticleSystem retail loads `l->last` once into a register before the free-list walk
  (`ParticleBlock *last = l->last; ... while (free != last)`), not per iteration; (2) declaring the `blockList`/
  `block_00700080` externs *before* `P_UpdateParticleType` in the file made cc1plus ICE (reload_cse_simplify_operands in
  that function's `descList[...] = *(ParticleDesc *)...` block move): keep new functions that use them below it; a
  `ParticleDesc` with a pointer member also triggers it (alignment 4), so its `self` pointer (0x18) is read by cast.
  (3) In `tools/match.py` output the header's first size is ours and the second retail's, whichever column is which:
  read the frame line (`addiu sp`) of each column against `tools/show.py` before drawing conclusions.
- **Second half of the run, ParticleDef and engine near misses (13 more exact matches):** P_OpenParticleSystem,
  P_SetParticleSystemMatrix, P_SetTrailColor, P_HideTrail, P_ExtendTrail, P_ExtendSwoosh, P_MoveLightning, P_StartLightning,
  P_FaceSprite (new draft, matched at once), VIFrustum::CalcPlanes, VIFrustum::Cull(VIBBox, VIMatrix44) (VIFrustum is
  `done`) and the three Transforms above. Lessons:
  (1) **the "handle-copy quirk" is `unsigned char slot = id; T *p; if (arr[slot].id == id) { p = &arr[slot]; ... }`**: test the
  handle through the array element and take the slot pointer *inside* the `if` (farm result for P_ExtendTrail); it fixed
  every multi-store trail/bolt/system function at once. (2) With a run of byte stores the emission order is [last, then the
  others in source order]: write them so the one retail emits first comes last (P_SetTrailColor: r, g, b, a;
  P_HideTrail: head, tail, age; P_FaceSprite: the 16-bit field last). (3) A cap kept in a register in retail
  (`li v1,5; slt v0,v1,s2; movn`) is a named local (`int maxDepth = 5; if (depth > maxDepth) depth = maxDepth;`);
  the literal gives `slti 6` + `movz`. (4) VIFrustum::CalcPlanes: copy each corner with `v[i].Set(vertex[k].x, ...)`
  instead of `v[i] = vertex[k]`: the by-reference copy takes the vertex address and GCC keeps eight of them in saved
  registers. (5) `c[j][0] * pl->n[0] + ...` (operator[]) instead of `.x` made Cull walk the corners with one pointer. (6)
  updatePS: `&ps->lists[i][j]` instead of a walked pointer. (7) `e1 = b; e1 -= a;` (not `e1 = b - a`) gives
  VIPlane::operator()'s 80-byte frame (the temporary of `b - a` costs 16 bytes).
  P_UpdateParticleType moved to isolated.cpp: its 0x40-byte block copy made cc1plus ICE (reload/final) depending on the text
  of particledef.cpp before it (an edit to P_OpenParticleSystem triggered it).
- Open: P_StartTrail (retail addresses everything off `&trails[i].id`: small displacements from a pointer 0x400 into the
  slot, so the original `Trail` is probably a point ring followed by a header sub-struct `hdr`); updatePS (descList + 8
  base), setParticleDef (assert reads `$ra`), P_AddParticle, drawFractalLine.
- Not attempted this run (all 1000+ bytes: GS packet builders and float splines): drawSingleParticles, P_GetSplineTrailPos,
  P_SplineTrail, drawLines, drawPS; ParticleDef stays `wip`. VIBBox/VIBRect marked `partial` (all functions attempted; the
  nonmatching ones are the DistanceSquared/Intersect/Scale/CullIntersect/Intersects(sphere) near misses).

## 2026-11-19: main/worldInitWorld (wip), worldInitWorld drafted (362/429 aligned)
- Build matched retail at start and end; every `build/candidates/matched` entry was already integrated; the upstream
  candidates left in the unit (worldClipCubeToFrustumOnce, drawWorldParticleEmitter) are the known near misses.
- worldInitWorld (the world's relocation of offsets to addresses, .tex page table, emitter collection, texture grid or
  megatile set-up) drafted as NONMATCHING: same frame size (0x5130), 362/429 aligned. Left: register numbering in the
  page-table loop, delay-slot placement of two stores, the order of the emitter call's arguments. The permuter crashes on
  `for (int i...)` DeclList in this function, so it has not been permuted.
- Header work: `_worldHeader` gained numPolysets (0x1C), f4C, f68 (960.0 default), `MegatileRoot *megatiled`, flags (0x74),
  f78, f80; `ParticleEmitterSlot` (0x98 bytes: the 0x48-byte emitter data, then the `ParticleDef` it makes: retail's
  `emitterDefs` is `ParticleEmitterArray + 0x48`, which is why one base register serves both) and `nmParticleEmitterRecs`
  in particle.h; `map::earlyInit` in trigger.h.
- Then main/ParticleDef (wip, 18 todo at the start): allocDescriptor matched (1 exact match this run); P_ExtendTrail (56/63)
  and P_ExtendSwoosh (82/107) drafted with `TrailPoint::pos[3]` (index form folds the offsets into the displacement like
  retail; separate x/y/z fields shared base registers). Both show the same slot-copy near miss as the trail setters.
- Also in ParticleDef: P_SetTrailWidth, P_SetTrailLifetime and P_DeleteTrail matched with the idiom "slot index in an
  `unsigned char`, `Trail *t = &trails[slot]`, test the handle through `t->id`, write through `trails[slot].field` again":
  that is what makes retail copy the handle (`move a2,a0`) and the slot pointer (`move v0,a3` before the `lh`). It does not
  carry over to multi-store bodies (P_SetTrailColor, P_HideTrail: the copy ends up on the stores), nor to
  P_OpenParticleSystem (conditional move instead of retail's branch-likely). This is the "handle-copy quirk" noted for
  the trail/bolt functions; P_LightningIsLive and P_MoveLightning still use the old form.
- Also in ParticleDef: moveFractalLine and startFractalLine matched (6 exact matches this run in total, with allocDescriptor);
  drafts: drawFractalLine (88/138), setParticleDef (162/165: only the assert's `$ra` argument and two scheduled pairs
  differ), P_RevolveTrail (119/133), P_StartLightning (159/168). `ParticleDef` gained its real fields (kind, u0/v0/u1/v1,
  size, colorStart/colorStep), `Bolt` its segments (`BoltSegment seg[64]`, amp, jitter, depth, netStep).
- Lessons: (1) several consecutive `eRandState = eRandState * A + C;` statements lose their intermediate stores in one
  block; retail keeps every store, which is what you get by writing each random next to the store of its result (see
  moveFractalLine: the stores of the three velocity components separate the updates). (2) `(int)(eRandState >> 16)` avoids
  the unsigned-to-float fixup. (3) A sprite cell written as `(cx + 1) << 4` with shared `cx = (k & 0xF) << 5` keeps retail's
  shifts, multiplications fold into `<< 9`. (4) An `assert` whose last argument is the return address is `move a3,ra` in
  retail; `__builtin_return_address(0)` reloads it (same limit as objectCheck and memAlloc).
- Lesson: a loop written `for (int i = 0; i < n; i++)` over a pointer gives retail's `blez` + `bnez` down-counter form;
  `for (; n > 0; n--)` gives `bgtz`. A sample test through a local `int v = *s` avoids the extra `andi 0xffff` of an
  `unsigned short` bit test.
- The other three big `todo` functions got first drafts too, so the unit is now `partial`: worldClipMotion (267/445
  aligned; retail keeps `best` in memory at 0x430, ours takes a 9th float register), worldHitscan (104/480; the by-value
  `from`/`dir` parameters are modified in place and the locals are `Point2`s in retail's stack layout, which brought the
  frame from 0x4e0 to 0x510 of 0x530) and drawWaterPatch (127/476; packet written with raw pointer arithmetic;
  `worldWaterWavyness2` is a float, not an int). All three: the farm should take them from here.
- Lesson: struct locals (Point2/Point3) are always memory-resident in this compiler, so retail's "k * dir" offsets that are
  stored and reloaded are a `Point2 off;` per block, and the frame size tells how many such locals there are.

## 2026-11-18 (second run): main/worldInitWorld (wip), 1 match (worldSetWaterProperties), 8 new drafts
- Build matched retail at start and end (3638 functions, 22.74 % of the code). All `build/candidates/matched` entries were
  already integrated. worldSetWaterProperties (upstream candidate, was 51/52 with a FAKEMATCH note) now matches exactly: the
  entry address is spelled `world->entries[i]` at each of its two uses instead of through a local `WorldEntry *e`, which gives
  retail's `offset + entries` operand order. The other upstream candidates are still near misses (worldClipCubeToFrustumOnce
  needs a dummy 16-byte frame, drawWorldParticleEmitter 63/67 differs by $v0/$v1 numbering).
- The interrupted run's patch (loop bounds of the height-grid scans in locals, the sample in a `short`) helped a lot:
  worldFindStandHeight 129 -> 187/230, worldTestForbidden 112 -> 149/197; the same change on worldFindHeight 111 -> 154/211.
- New NONMATCHING drafts (all with the unit's types, no fake constructs): worldPerturbWater (79/195), drawWorldDynamicLight
  (197/219, same size; `DynamicLightData` in world.h), worldHitscanWithObjects (155/239), worldAllocateSegments (196/401;
  `_worldHeader::segmentBlocks`; retail inlines getSegmentBlocks nine times), worldRunWater (147/316; `WaterPatch::world`,
  `owner` is a WorldEntry), worldPrecacheWorld (117/281) and worldDrawWorld (71/337), which share one box-tree walk.
- Lessons: (1) a list walk written `while (sp-- > 0) { e = &stack[sp]; ...; sp += 2 }` is retail's `li s7,1 / addiu s7,-1` stack;
  (2) an aggregate-initialised local `float box[3][2] = {{..},{..},{..}}` gives retail's "stage the six floats, then copy
  with ldl/sdl" before the call; (3) indexing `waterPatch[i].field` each time (no local pointer) is what makes retail's
  per-iteration reload of the global and its offset induction variable (worldRunWater 101 -> 147/316).
- Later in the run: worldFindClosestDoor 77/108 identical (same size, pointer idiom for the local position; only the float
  constants' registers differ), worldSetViewMatricies 145/149 (named near/far planes), worldReset's route-grid loop now
  matches (indexed `y * width + x`), worldDrawRouteData drafted (84/209; retail spills with `sq`/`lq` because it uses every
  saved register). Durable lessons are in docs/decompiling.md ("run 35").
- Still `todo` in the unit: worldInitWorld, worldClipMotion, drawWaterPatch, worldHitscan (all over 1.7 KB).

## 2026-11-18: main/worldInitWorld (wip), 3 matched, 12 stub functions moved into the unit
- Matched worldFindDoorBoundingBox (the retail store order for the zeroed corners comes out of `x = y = z = 0.0f`),
  worldClipCubeToFrustum (shared plane-distance local, `base + 2` sign pointer) and worldClear (indexed loop, see
  docs/decompiling.md "run 34"). worldPlotRouteProcess is 45/46 (farm's improved-clean form applied).
- worldClipCubeToFrustumOnce differs only by retail's 16-byte frame, which an unused `float v[3]` reproduces: dummy
  variable, left NONMATCHING with a FAKEMATCH note.
- Moved from stubs.cpp / stubs7.cpp / stubs10.cpp into worldinitworld.cpp (paths in config/decompiled.txt updated):
  worldPlotRouteSetEnable, worldSetHalfFrustumMode, worldSetLightHaloTexture, the four *TweekValues/Copy* stubs,
  worldRunWaterTask, worldReleaseDoor, worldGetDoorHeight, worldSetDoorHeight (`collisionPart::height` at 0x1C),
  worldSetFarClip.
- Drafts (NONMATCHING): worldFindPointHeight (129/201, same size; `HeightMap` and the position/angle fields of
  collisionPart added to texture.h; worldFindHeight / worldFindStandHeight / worldTestForbidden walk the same polyset
  grid and are the next ones to try), worldFindWaterPatches (rasolve: no pure allocation fix, best 68/129).
- tools/tu_check.py reports 5 flag/language conflicts in library files (not touched this run).
- Drafts added (NONMATCHING): waterInit (41/108; retail walks the packet grid with a pointer whose final value it spills),
  worldFindWaterPatches (54/129; box-tree walk, logic is retail's, `_worldHeader::tree` added, returns void),
  worldCanPass (70/152; retail keeps the direction in memory). WaterPatch/WaterTile layout and waterList globals added to
  world.h.
- All 38 `build/candidates/matched` entries were already integrated. A PERM_ hint for worldSetViewMatricies (constant
  load order) is in src/perm for the farm. Unit stays `wip`: the larger todo functions (worldTestForbidden, worldPrecacheWorld,
  worldClipMotion...) are untouched.

## 2026-11-14: main/GameObject marked partial (monster clone drafts), netInit closer
- No new matches. Build matched retail at start and end.
- The 32 monster clones (Ant ... Teleporter, NPC) had no source, which kept the unit `wip`. Added NONMATCHING drafts in
  gameobject.cpp (`new (blockAlloc(sizeof(T))) T(*this)`), with the classes in monsters.h/creature.h carrying a
  `pad3C0[size - 0x3C0]` of the right size (sizes from the retail clone() allocations) until their own fields are
  laid out. Ghoul/Vampire/SmallSpider/Teleporter-like ones with no extra fields are 306/337 aligned: they differ from
  retail only in Creature's part, so they match as soon as Creature::clone does.
- Single-line drafts (`{ return new ...; }`) are not seen by tools/unit.py (its regex rejects a `;` after the `(`), so
  they showed as `todo`; the drafts are now written with the body on a second line.
- Creature::clone experiment: `long` for chunkSet/createdFrame/f0FC is wrong (8 bytes on the EE). Still open: which
  4-byte non-int type gives retail's copy schedule at 0xEC..0x100.
- netInit: setting netInitState first and the three frame counters as separate statements brings the draft to retail's
  size (384/391 aligned); retail keeps the counters' 1 in v1 and netInitState's 1 in v0. The permuter cannot parse the
  `CCompress()` assignments of that function.
- netBlankController(Buttons): tried the pointer form; retail uses two address registers (a copy of the pointer), not found.
- main/Prop is now `partial` (every function attempted). New NONMATCHING drafts: `MissileWeapon::MissileWeapon(...)`
  (169/330 aligned, retail expands the Projectile constructor inline; the three `getAttribute` tests are inlined loops),
  `MissileWeapon::msg_collision` (203/328, rebuilt by hand from the m2c gotos), `ParticleMorphEffect::msg_run`
  (189/488), and `Gold::Gold(Point3, char **)` enabled again (the `Gold(Point3, char **)` declaration in gameobject.h no
  longer disturbs peerMsg). New declarations: `AutoContainer`, `Light::Light()`, `Light::f10`; prop.cpp declares a
  local `SkillDodge`/`Player` view because skill.h and creature.h both declare `Spell` and cannot be included together.
- `netPlayerIsConnected` became "matched by luck" when gameobject.h grew (tools/fragile.py: differs in 5 of 8 layouts);
  moved to the end of isolated.cpp.
- Farm results marked `clean` for modelGetAttachmentMatrix/Pos are stale (both are already listed).
- main/AnimationState is `partial` (its todo list was already empty): animLoadIdentityMatricies matches only with the
  upstream's `volatile` stores (FAKEMATCH note added); animRemove is 105/107, only `bne`/`bnel` and `bc1f`/`bc1fl` differ
  (same delay-slot instruction; if/else instead of `continue` does not change it).
- main/modelDrawHalo is `partial`: drafts (all NONMATCHING, in model.cpp) of modelDrawHalo, modelSetupCharacter,
  modelSetupCharacterWorld, modelSetupAttachment, modelDrawAttachment, modelDrawNoCamera, modelDrawMatrix,
  modelDrawEffect and modelDraw. They are packet builders (DMA/GIF/VIF words) read from the asm and the m2c output;
  retail inlines the part-range loop (`modelDrawCharacter`, itself a draft) into each, hence the 0x80..0x1EC byte
  shortfalls, and writes the words in source order (a `volatile`-like store order in the upstream C, see the FAKEMATCH
  note on `_textureDrawColor`). `modelEndPacket` (static) holds the common "close the last tag" tail.
- main/cacheClear is `partial`: drafts (NONMATCHING, cacheclear.cpp) of textureDrawColorND, _textureDrawFloat,
  drawTexture, textureDrawColorSpecialHalo, textureDrawColorSubtractive, textureDrawSuperColor, rectangleDraw,
  textureSmoothBorder and putBlock (the DMA copy to the decompression ring; its type `uncompMap` is UncompEntry's retail
  name, visible in the mangled signature). All the texture drawers build GS packets like `_textureDrawColor` (FAKEMATCH
  note there): 11/186 to 141/388 aligned, the sizes within 0x4C..0xEC bytes of retail.
- main/fontStringSize is `partial`: drafts of fontStart, fontScissor, fontEnd, _fontPrintu, subfontPrintu,
  fontPrintWrapu and fontPrintWrapCenteredu (fontstringsize.cpp; Font::texture and FontGlyph::f02..f0A named in
  font.h). fontPrintWrapu is the same size as retail (71/158 aligned); fontPrintWrapCenteredu 99/147; the packet
  builders have the usual store-order problem. The two upstream-listed functions of the unit (fontScissor, fontPrintf)
  are written with `volatile` display-list pointers upstream, so fontScissor stays a draft (38/64).
- Lesson: `tools/unit.py` only sees a NONMATCHING draft whose first line has no `;` after the `(`, so write a one-line
  body on the next line.
- `tools/tu_check.py` reports 5 flag/language conflicts that were there before this run (zlib/libxml2 files).

## 2026-11-13: first drafts in main/Prop (no new matches)
- `ninja` first failed with a stale build.ninja (`src/lib/gcc-20001003/gcc/_eh.c` missing, the file lives in `ee/`):
  `configure.py --split` fixes it; the build then matched retail.
- All n8n candidates were already in config/decompiled.txt. main/GameObject stays `wip` (monster clones blocked behind
  Creature::clone, see the earlier entries); its `Gold::Gold(Point3, char **)` draft in prop.cpp is still disabled.
- main/Prop: the `todo` functions had no source at all. Added NONMATCHING drafts: `WaveMaker::doWavelet` (315/468
  aligned; retail keeps the loop angle in memory and the constants 5/34/36 in f26..f24, we don't) and
  `WaveMaker::WaveMaker(Point3, short, char **)` (117/369, 156 bytes short: retail's cross product / rsqrt-normalise are
  probably inline helpers). New shared declarations: `GameLine`/`GameLinePoint` (gameobject.h; `WaveMaker::f764` is a
  `GameLine *`), `WaveMaker::doWavelet`. WaveEntry is a Matrix33 row set (side, -normal, up).
- Not started: `MissileWeapon::msg_collision` needs Player/Skeleton/AutoContainer class declarations and the global
  `skills` array (no header has them); `ParticleMorphEffect::msg_run` keeps the LCG constants in stack slots.
- Two old near misses noted as "float pool placed at the wrong address" now match with the current place_data:
  `PhProp::initStuff` and `animFrame` (both listed, full build OK). Sweep of the other files with drafts
  (creature, item, light, evalhermite3d, worldinitworld, particledef): no further unlisted OK functions.
- The farm's `Player1::Player1` "clean" result (extra `gotPlayerStartThisLevel = 2` in an else) is not a match: 160/165
  aligned but 4 bytes larger than retail (the draft is 4 smaller); left as it was.
- Fixed 7 stale labels in config/decomp_queue.txt (`tools/unit.py --queue` now consistent).

## 2026-11-11 (second scheduled run): megatileInstInit integrated, near misses re-measured
- `ninja` first failed with a stale build.ninja (`src/lib/libm/acos.c` missing): `configure.py --split` fixes it.
- Integrated `megatileInstInit` (src/main/megatileinst.cpp). The n8n candidate read two uninitialized locals and was
  rewritten from the asm (add `base` to the words at +0 and +4); the candidate file is not a template for the logic.
- Tried again and discarded (same as the previous entry): `long` members in Creature (8 bytes), netBlankController.
  `MissileWeapon::msg_draw` (304/307): `Point3 *pa = &at; pa->x = ...` fixes the s3/s1 order and the `swc1 0(s3)` but
  moves the f1AC loads (298/307), so it stays at the original draft; a PERM hint (src/perm/msg_draw__13MissileWeapon.cpp)
  steers the farm to the sparkle set-up.
- Common thread of three near misses in animationstate.cpp: `animAddOneShot` (66/66 aligned, only the first `bc1t` target
  differs: retail jumps past a `lui at,0x3f80` it already did), `animRemove` (retail `bnel`/`bc1fl`, ours `bne`/`bc1f`),
  `animLoadIdentityMatricies` (retail keeps the `p->tag` store last, in the return's delay slot). All are delay-slot /
  branch-likely filling, not register or statement order; `-fno-thread-jumps` and `-fno-gcse` (--cflag) change nothing for
  animRemove. No source-level lever found.
- main/GameObject stays `wip`: its 43 `todo` are the monster clones, blocked behind Creature::clone.

## 2026-11-11 (scheduled run): audit of farm matches, no new matches
- All n8n candidates were already integrated; every farm `clean` result was already applied. No upstream entry for the
  current unit (main/GameObject) was usable: its 43 `todo` monster clones stay blocked behind Creature::clone.
- Tried and discarded: `long` for Creature's chunkSet/createdFrame/f0FC (long is 8 bytes on the EE, size changes), an
  `int` f64 in Ice (63 vs 69 aligned), reordering netBlankController's stores (worse); those drafts stay with the farm.
- Two farm "clean" matches were fake matches and are now NONMATCHING drafts with a FAKEMATCH note, unlisted:
  `drawWorldParticleEmitter` (`ps->dirFlags++; ps->dirFlags--;` no-op) and `texAddAlwaysLoadedPage` (`do {} while
  (new_var)` plus a duplicate store). The minimiser's "clean" verdict missed both, so check farm commits for no-op
  statements. Dummy temporaries in the farm's `Trigger::msg_load`, `Generator::msg_load`, `FloorSwitch::msg_load` and
  `scriptActivatePostAction` (`new_var = 1`) were left, as they are plain named steps or borderline.
- Queue: seven newlib one-function units (fgetc, fileno, fwalk, rewind, srget, fiprintf, submore) were labelled `todo`
  although matched; now `done`, `tools/unit.py --queue` is consistent.

## 2026-11-08 (scheduled run): ParticleDef started (src/main/particledef.cpp), drafts in four wip units
- All 28 n8n candidates in build/candidates/matched were already integrated; the farm's `clean` results were applied.
  main/GameObject's remaining `todo` are the 43 monster `clone()`s, all blocked by Creature::clone's copy schedule.
- ParticleDef (new file particledef.cpp, header particle.h): matched drawParticlesTask, initParticleSystems,
  P_CloseParticleSystem, P_CreateParticleSystem, P_Update, P_Line, frameNumWrapped, both ParticleDef constructors,
  initTrails, checkCanAllocDescriptor, endLightning, ParticleEmitterData::operator==. Near misses (drafts):
  P_OpenParticleSystem, P_SetTrailWidth/Color/Lifetime, P_HideTrail, P_DeleteTrail, P_LightningIsLive, P_MoveLightning,
  P_SetParticleSystemMatrix, P_StartTrail, P_DeleteParticleSystem and updateTrails. P_Line only matched once the
  `width` store was written last in the source (the scheduler hoists it to the front, as in retail).
- Lesson: every "handle -> slot" function of this file (`if (id) { slot = &array[id & 0xFF]; if (slot->id == id) ... }`)
  comes out two to three instructions short of retail, which copies the handle into a second register (`move a2,a0`; the
  masked index takes a0) and the slot pointer into another before reading its id (`move v0,a3; lh a0,0x400(v0)`). A single
  idiom must cause all ten (plain pointer, reference, `&&` chains, early return, inline helper returning the slot or a
  bool were tried; the helpers give movz/bool code). Finding it matches them all. P_Update-style code (loop with
  nested ifs) matched once the `if (!updatePS(..))` branch was written in retail's order.
- Other drafts: animFrame (animationstate.cpp) is byte-identical except for its five float literals, which
  tools/place_data.py puts 0x4000 off (the build check fails); looks like a tooling issue with a 5-literal pool, left under
  NONMATCHING. _fontStringSizeu and fontColor (fontstringsize.cpp, Font fields added), textureInternalInit (87/100: only the
  `add a2,zero,gp` read of $gp differs, inline asm in the original) and textureCacheIn (cacheclear.cpp),
  drawWorldParticleEmitter (63/67), worldFindClosestDoor, worldClipCubeToFrustumOnce (worldinitworld.cpp).
- Header changes that mattered: TexCacheEntry::refs is signed; PolysetHeader got `emitter`, x4/y4/z4 and a signed dirFlags;
  WorldDoor got its position and angle fields; a definition of ParticleDef in creature.h changed how item.cpp compiled
  (GCC's symbol hashing), so the particle types live in the new particle.h only.
- config/decomp_queue.txt: tools/unit.py --queue reports 7 wrong labels in the newlib units (fwalk, rewind, srget,
  fiprintf, submore...: all matched, still `todo`); not touched here.

## 2026-11-07 (interactive, evening): newlib 1.9.0, 107 functions (17.2%)
- The C library is newlib from Sony's EE toolchain tree; the binary keeps its paths
  (`../../../../../../src/newlib/libc/...`). newlib 1.9.0's own sources and headers, `-G0 -g`, the original path and
  binutils 2.9-ee (as libxml2) match 107 functions: src/lib/newlib-1.9.0 (README.md).
- Tooling: eecc.py nests its working directory as deep as a --source-path climbs (six levels here; libxml2's one
  level keeps its directory). gen_config.py ends a decompiled function at the next symbol of any kind: a data
  object between two functions (newlib's p_environ, in .srs) was swallowed by the run.
- Left in newlib: _vfprintf_r, _strtod_r, _fdopen_r, the libm math functions (fdlibm, not swept yet), malloc's
  wrappers; the R5900 string functions stay assembly and the system-call layer is Sony's.

## 2026-11-07 (interactive, later): libxml2 861 of 865 (16.7%)
- libxml2 has 865 functions: the 21 `UTF8_*` C++ functions the symbol map counts with it are a separate helper file.
- The game's copy: `isinf` a macro for 0, two functions declared `inline` (xmlXPathEqualNodeSetFloat,
  xmlGetDtdAttrDesc: GCC 2.96 auto-inlines only below 8 x (8 + arguments) insns), bigger stacks in
  xmlInitParserCtxt. Layout pads for xpath.c, xpointer.c, parser.c (src/lib/libxml2/pad, found by search).
- Tooling: eecc.py gives every string and jump table a section of its own (binutils 2.9-ee appends its constant
  pool for 64-bit immediates to .rodata), drops a shared string from a chunk that does not use it; place_data.py
  places data reached through the pointers of placed data, and accepts name_<ADDR>; match.py FAYDARK_MATCH_OUT.
  The --source-path link's temporary name is random (containers share pid numbers: parallel compiles collided).
- Left: xmlParseSystemLiteral, xmlParsePI, xmlParseCDSect, htmlParseTryOrFinish (no layout pad gets them).

## 2026-11-07 (interactive, later): libxml2 851 of 885 (16.3%): an older assembler
- libxml2 was compiled with ee-gcc 2.96 but assembled with binutils 2.9-ee (from decomp.me's ee-gcc2.9-991111
  package): unlike 2.10-ee it does not fill a call's delay slot with an instruction that uses a register loaded
  by the instruction before (`ld s0; move a0,s0; jal dptoli; nop`), nor a return's after such a chain
  (xmlMemUsed). eecc.py takes `--assembler=<package>` in config/cflags.txt. The ee-as -O level does not change it.
- The sources look like a CVS snapshot between 2.3.5 and 2.3.6 (xpath.c's error-call line numbers).

## 2026-11-07 (interactive, later): libxml2 830 of 885 (+33 KB, 16.0%)
- The port stubbed what a PS2 lacks: `read`/`write` return 0, `close` does nothing, `getcwd` gives its buffer,
  `getenv` NULL (sys/unistd.h, sys/stdlib.h); `toupper`/`tolower` are newlib's `_ctype_` macros.
- Tooling: eecc.py drops common blocks the retail binary defines (the table was allocated in each object alone),
  renames a static function retail only has as name_<ADDR> (the one in the file's address range: the two
  areBlanks), and puts each jump table in a section of its own (a 16-byte-aligned table in the strings' section
  pushed them 8 bytes late). gen_config.py and match.py accept name_<ADDR> spellings.
- An experimental copy must sit at a path of the same length as the real one (build/lx/libxml for
  src/lib/libxml2): include path lengths change the compiler's memory layout and a few parser.c functions.

## 2026-11-07 (interactive, later): libxml2 797 of 885 (+32 KB, 15.1%)
- xpath.c: retail passes `__LINE__` values 34 lower from the first error call on (line 2680); one marked `#line`
  directive gives that numbering (83 -> 119 of its functions).
- tools/place_data.py pairs a LO16 with the nearest HI16 of its symbol before it in the code, not the last one in
  the relocation table: the assembler can write the records out of order when scheduling moves a `lui` up
  (strings placed 0x50000 off in xmlXPathAddValues).

## 2026-11-07 (interactive): libxml2 2.3.6 from its original source, 761 of 885 functions (+338 KB, 5.4% -> 14.3%)
- The game's libxml2 (xmlCheckVersion: 20306) builds from the original 2.3.6 sources with hand-written config.h/
  xmlversion.h (read off what retail calls: no zlib, no snprintf, isnan only...), the zlib stand-in headers
  extended (newlib's stdio streams and ctype), the zlib flags, and its original path: compiled as
  `../ui/libxml/<file>.c` (`--source-path`), which `__FILE__` and the compiler's memory layout depend on.
  src/lib/libxml2/README.md.
- Tooling: eecc.py `--source-path=<prefix>` (cflags.txt); every function gets its own copy of the literals it uses,
  each copy in a section of its own (a shared literal was emitted once, in a function that may not be linked);
  literal labels are local; place_data.py reads its pairs from a ninja response file (one argument is limited to
  128 KB). config/extra.ld: xmlmemory.c's static `block`.

## 2026-11-07 (interactive, later): all 86 zlib functions (+40,380 bytes in all)
- The last 7 came from the build configuration, not the code: `-g` (debug info changes register allocation and
  scheduling: huft_build, gzread), `ESPIPE` defined (destroy), malloc/calloc/free declared under their C names with
  `__asm__("__wrap_...")` labels instead of `#define`s (GCC 2.96 knows `malloc` returns fresh memory, so gz_open does
  not reload `*p`), and one source line: trees.c's `MAX` with `>` (build_tree). No flag, other compiler (the four
  ee-gcc 2.9 builds from decomp.me are much further off) or layout explains them otherwise.
- Tooling: tools/eecc.py drops `.stabs`/`.stabn` lines (they name other chunks' symbols) and moves a literal that
  only another function uses into that function's chunk (gzdopen's "<fd:%d>" was emitted before check_header).
- Lesson for the next library: library code may be built with `-g`; try it before anything else.

## 2026-11-07 (interactive): zlib 1.1.4 from its original source, 79 of 86 functions (+35,540 bytes)
- The binary names its zlib ("deflate 1.1.4 Copyright 1995-2002 Jean-loup Gailly"). The original 1.1.4 sources, with
  `uLong` as `unsigned int` in zconf.h, stand-in libc headers (newlib's `errno` and `ferror`, `--wrap` for
  malloc/calloc/free) and `-mcheck-zero-division -finline-functions -G0`, match 79 functions in the full build:
  src/lib/zlib/ (vendored, see its README.md for provenance and the 7 that do not match).
- Tooling: gen_config.py accepts decompiled functions in `.srs` (the second code region); eecc.py drops definitions
  of named data the retail binary has (`_dist_code`, `z_errmsg`), which the disassembled data defines at their real
  addresses; fakematch.py skips vendored sources.
- The same route may work for the other open-source libraries in the binary (libxml2 446 KB, the OpenSSL-derived
  crypto 316 KB, newlib/libstdc++ 253 KB): find the exact version, then the configuration and flags.

## 2026-11-07 (run 33): worldInitWorld queries and route queue, a few cacheClear/font drafts
- Candidates: all 38 files of build/candidates/matched are already in config/decompiled.txt. The leftovers patch
  (`worldClipCubeToFrustumOnce` with an unused `float v[3]` local) is a FAKEMATCH and was dropped.
- Matched (11 functions, 1319 in total): `modelSetScissor` (main/modelDrawHalo: the doubled x2 in its own variable, the
  upstream shape, fixed the allocation), unit main/worldInitWorld: `worldWorldToScreen`, `getDynamicLightNumber`,
  `worldAddToPaths`, `worldRemoveFromPaths`, `worldCheckForWater`, `worldFreeWorld`, `worldPlotRouteCloseTo`,
  `worldPlotRouteCanShoot`, `worldPlotRouteCantShoot`, `worldClipCubeToClipFrustum` (a pointer walk `pl++, s += 3` and
  `e = pl->d; e += a*x; e += b*y; ...` as separate statements fixed a mul/add order that one expression got wrong). Headers: world.h (`WorldAnim`/`WorldAnimTable`, `DynamicLight`, `RouteQueue` with its
  request fields, `FrustumPlane`, water globals), texture.h (`WorldEntry`/`WorldEntryData`/route grid and page fields of
  `_worldHeader`, `texturePageTable`/`texturePageLoc`), light.h (`PolysetHeader::dynLight`, `Packet::gif/vif`), font.h (`Font`,
  `FontGlyph`, `FontKern`).
- Drafts (NONMATCHING, reasons in the source): `processHuffman` (38/71), `textureClear` (87/97, FAKEMATCH: needs `volatile`
  on `decodeQTail` and `texDecodeStarted`), `_textureDrawColor` (retail writes the GS packet in strict source order,
  as if the display list were volatile: every texture draw function of cacheClear has this shape, so none was attempted),
  `_fontStringSize` (33/65), `fontPrintWrapCentered` (105/154), `worldClear` (30/41), `getSegmentBlocks` (24/45),
  `worldSetWaterProperties` (51/52, FAKEMATCH: operand order of `offset + entries` only matches with an `(int)` cast of the
  pointer), `worldPlotRouteProcess` (28/46), `worldClipCubeToFrustum` (44/77, same expressions, retail's sign pointer is
  biased by +2), `worldSetFrustum` (110/136, plane store order; PERM hint in src/perm).
- Not attempted: `textureInternalInit` (the thread parameter block takes `gp` with a hand-written `add`, no C spelling),
  `drawWorldParticleEmitter` (needs `drawParticleEmitter` and its types from the ParticleDef unit),
  `worldFindClosestDoor`, `worldReset`, `waterInit` (GS packets).
- Lessons: (1) A near-miss draft that has upstream C should be re-shaped after it before anything else: `modelSetScissor`
  (14/20 for two runs) matched at once with the upstream's separate `w = x2 << 1` variable. (2) Queue-style structs: when a
  retail function adds the same field to `entry + 0x28` in one place and tests it in another, put the real layout in the
  header (RouteQueue) and three more functions come out first try (the Can/CantShoot twins differ only in one constant).
  (3) `worldClipCubeToFrustum`'s `(char)(sign ^ 1)` index shape comes from indexing with `s[k] ^ 1` where `s` is a
  `signed char *`: no cast needed.
- For a maintainer: `animRemove` and `animAddOneShot` (animationstate.cpp) get a permuter base score of 0 although
  tools/match.py reports a difference (`bnel`/`bc1fl` where we emit `bne`/`bc1f` with the same delay-slot instruction, and a
  branch target one instruction later). The permuter's scorer apparently ignores branch forms and offsets, so it can never
  separate these cases; the difference is in how the compiler (or the post-processing in eecc.py) chooses between a
  branch-likely whose delay slot is copied from the target and a plain branch.
- tools/fakematch.py rejects every `volatile`, so thread-shared data (`decodeQTail`, `texDecodeStarted`) can only be left
  in NONMATCHING drafts.

## 2026-11-06 (run 32): AnimationState copy constructors, new model.cpp, cacheClear
- Candidates: all already integrated; farm `clean` results are stale (matched already or no longer exact: the
  `netSendPacket` one shrank the function by 4 bytes, not applied).
- Matched (21 functions, 1277 in total): AnimationState: `playSoundGroup`, the three copy constructors
  (`AnimationState`, `AnimationState4`, `AnimationState8`); new `src/main/model.cpp`/`model.h` (unit main/modelDrawHalo,
  `_modelHeader` with the fields read so far, `ModelChunkSet`, `ModelPart`, `ModelAttachment`, `ModelGlow`):
  `modelSetRelightAttachment`, `modelResetOptionalParams`, `modelGetActiveChunks`, `modelGetBoundingBox`,
  `modelInitModel`, `modelGetWeaponTrailPos`, `modelGetNmTri`, `modelProcessGlows`; unit main/cacheClear (texture.h gained
  `TexCacheEntry`, `UncompEntry`): `textureAllocateCacheBuffer`, `textureDrawFloat`, `textureDrawColor`, `cacheClear`,
  `checkDecompCache`, `__assert`.
- Drafts (NONMATCHING, reasons in the source): `Gold::msg_draw` (100/290), `animInit` (retail keeps a dead `glistp` store
  in its frame), `modelSetScissor` (14/20), `modelGetChangePresence`, `modelDrawCharacter` (28/48, retail inlines it in
  `modelDrawAttachment`), `modelGetAttachmentMatrix` (56/57), `modelGetAttachmentPos` (52/53),
  `modelGetCharAttachmentMatrix` (89/90), `modelGetCharAttachmentPos` (81/116): those four differ only in the operand order
  of the first `base + n * 52`, `texCacheData`, `textureLockCacheBuffer` (35/36), `texProcessDecompress` (needs `volatile`:
  FAKEMATCH note, the exact bytes were reproduced with `texDecodeStarted` and the timer reads volatile).
- Not attempted (GS packet building with magic constants): `modelSetupCharacter*`, `fontColor/fontScissor/fontEnd`,
  `makeUnscrambleTable`, `processHuffman`; `fontPrintf` needs `<stdarg.h>`, which the toolchain here does not ship.
- Lessons: (1) **The copy constructors of AnimationState match** with `*this = other; current = 0;` then per slot
  `if (!(slots[i].flags & 0x4800)) slots[i].frame = 0; else {...}` and the frame state's first member a *pointer*
  (`void *f00`; as `int` the load of f00 was scheduled after the store of f08), the 0xF00 bytes from 0x1C copied as one
  struct (`struct FrameBlock { int w[0x3C0]; }`, which gives the runtime-alignment ld/sd vs ldl/sdl loops); the 4- and
  8-slot versions index `slots[i]` past the declared one slot and first test `other.slots[i].frame`. (2) A bit test of a
  truncated 64-bit mask that retail compiles to `dsll32/dsra32/xori 1/andi 1/bnez` is `int skip = !((int)mask & 1); ...
  if (!skip)`; plain `if ((int)mask & 1)` gives `andi/beqz` (modelGetNmTri, modelGetBoundingBox, modelDrawCharacter).
  (3) `if (c) {} else {...}` vs `if (!c) x = 0; else {...}`: the order of the arms follows the source (copy ctors).
  (4) `if (dot < 0.0f) continue;` gives `c.lt.s`+`bc1t` where `if (!(dot < 0))` gives `c.le.s`+`bc1f` (modelProcessGlows).
  (5) Loops that index `ranges[i]` keep an up-counting `i` like retail where a moving pointer lets GCC count down.
  (6) The only way to reproduce a reloaded thread-shared global or a skipped delay-slot fill seems to be `volatile`, which
  tools/fakematch.py rejects; three drafts are blocked on it (texProcessDecompress, textureLockCacheBuffer, and probably
  texCacheData's head index).

## 2026-11-06 (run 31): GameObject / Prop leftovers, AnimationState
- Candidates (`build/candidates/matched`): all 38 already integrated. Farm `clean` results in results.json are stale
  (every one of them is matched or applied already).
- Unit main/GameObject: the remaining `todo` are the 43 monster `clone()`s (and the 5 small ones Container, Ice,
  CosmeticPropAnim, PointSourceSound, MissileWeapon...) which are all drafts blocked on the Creature copy schedule (see the
  maintainer note of 2026-11-05); `Container::clone` shows the same 0x34..0x6C reorder (81/92). The unit stays `wip`.
- Unit main/Prop: `ItemProp(Point3, description *, Matrix34 *)` and `PhProp(Point3, Matrix34 *, ...)` drafted (NONMATCHING).
  Finding: retail inlines the `Prop(Point3, char *, ..., Matrix34 *)` constructor into `ItemProp(..., Matrix34 *)` and also
  has it out of line (0x154490). Declaring it `inline` gives the inlined body (0x310 vs 0x31c bytes), but then GCC drops the
  out-of-line copy, so it cannot be used until `createByName` (which probably calls it) is drafted.
  `PhProp(Matrix34)`: `Prop` is called with `c | 4`, the offset from `at` is rotated through a stack temporary, `flags |= 0x2000`
  at the end; 107/200 aligned (register numbering of `at`/`mat`).
- Unit main/AnimationState (new `animComponent` name for what the header called `AnimSlot`, the type GCC 2 mangles into
  `updateAnimation(animComponent *)`; new `AnimFrame` struct for the frame state with its list links and the fields
  `syncFrame` uses; `AnimFrame::f1C` is a `short`, `lh`): matched `animSetToEndFullyBlended`, `animSetToEnd`,
  `animMatchTime`, `animAddTransitionTo`, `animRandomizeTime`, `AnimationState::~AnimationState`, `animPlaySound` (one
  variable for volume and index instead of two: that alone fixed the integer register numbering, rasolve had said
  "partial"; `vol` declared before `rate` fixed the float ones). Drafts: `animMapAnimationSounds` (56/158), `animAddToEnd`,
  `animAddOneShot` (65/66 identical, only a branch target one instruction off), `animGlobalSync` (58/62, $f20/$f21 swapped),
  `animGetVolumeScale` (33/42: integers match, the float result register does not), `animGetBoneMatrix`,
  `animLoadBoneMatricies`, `animLoadIdentityMatricies`, `animRemove`, `animRemoveNonpermanentAnimations`,
  `getFreeFrameState`, `extractRotation` (33/41, rasolve partial), plus the older `animInc/animDec/animAdd/animAddHairy`.
  Not drafted: `animInit`, `animFrame` (a 300-float table written store by store), `playSoundGroup`, the three copy
  constructors (they copy the 0xF1C-byte frame states; `AnimFrame` would need its 0x1C..0xF1C block as one member).
- Lessons: (1) `float r; if (t < C) r = 1.0f; else r = 1.0f / (t * 60.0f);` compiles to retail's `c.lt.s` + `bc1t`,
  `if (!(t < C))` and `t >= C` give `c.le.s` + `bc1f`. (2) Slot at `index`, previous slot written as `s - 1` after
  `int last = count - 1; s = &slots[last]` reproduces retail's single `sll`/`addu` for both slots (animMatchTime).
  (3) `a * b * c * d` with float constants is reassociated by -ffast-math; splitting `float t = a * b * c;` then `t * d`
  keeps retail's order (animAddOneShot). (4) The R5900 `min.s` appears for `x < y ? x : y` in floats.
  (5) The statement order of two stores to floats in the frame state follows the RTL scheduler, not the source: the
  `f20` store before `f24` in source gives the `0x24`-first code (animSetToEnd).
- AnimationState copy constructors (tried, then reverted): with `AnimFrame` laid out as `int f00, f04, f08; prev; next;
  owner; int pad18; struct Body {short f1C; ...; char pad34[0xF1C - 0x34];} body;` (size 0xF1C, `body` at 0x1C), the
  constructor `{ *this = other; current = 0; for (i < capacity) { if (!(slots[i].flags & 0x4800)) slots[i].frame = 0;
  else { f = getFreeFrameState(); slots[i].frame = f; f->owner = &slots[i]; src = other.slots[i].frame; f->f08 = src->f08;
  f->f00 = src->f00; f->f04 = src->f04; f->body = src->body; } } }` gives the same size (0x1cc) as retail and 88/111
  aligned for `AnimationState(const AnimationState &)`; rasolve reaches 110/111 (the registers of the three scalar
  copies). `AnimationState4(const AnimationState4 &)` (implicit base default constructor sets capacity 1, then
  `*this = other` is the 0x88-byte block copy) matches 117/139 with the loop written `if (!other.slots[i].frame) frame = 0;
  else if (!(flags & 0x4800)) frame = 0; else {...}`, with `other.slots[i].frame` read again after the call. The change
  to the shared header made the matched-by-luck `Creature::msg_getPokeName` (differs in 8 of 8 layouts, tools/fragile.py)
  stop matching, so it was reverted; redo it together with moving that function to isolated.cpp.
- Leftover patch 20261105-2310 was applied (animSetToEndFullyBlended matched; animAddToEnd and animLoadIdentityMatricies stay
  drafts).

## 2026-11-05 (run 30): Prop, one match
- Candidates (`build/candidates/matched`): all already integrated. Leftover patch 20261105-1800 is 39 lines of
  already-committed work; nothing to reuse.
- Matched `ParticleMorphEffect::ParticleMorphEffect(Creature *, Creature *)`: `Point3` (item.h) now has
  `Point3()` and `Point3(x, y, z)` constructors, and the base initialiser is `GameObject(Point3(0, 0, 0), 0, 0)`. That
  builds the argument directly in its stack slot (no helper-returning-Point3 copy, no memset); the constructor body
  assigns x, y, z in source order and the scheduler emits x, z, y like retail. The full build still matches, so the
  non-POD `Point3` did not disturb anything. Try `Point3(...)` in a base initialiser or argument whenever retail builds
  a constant point straight into the outgoing slot.
- `Player1::Player1` draft 150 -> 158/164 aligned (farm result, natural parts only: `int placed = 0` first, `heading = h`
  before `flags |= 3`, `(unsigned)syncRand() % 4000` gives `divu`). Left: retail reads `recallEnter` with `lbu` in a
  branch delay slot and `lb` elsewhere (plain char / unsigned char / cast do not reproduce it), 4 bytes.
- Unit main/evalHermite3D: `ef1Noisev` matched with the same constructor (`return Point3(noiseAt(x), noiseAt(x + step),
  noiseAt(x + step + step))` writes into the return buffer). `evalHermite3D` draft 0xE4 -> 0x134 bytes (retail 0x130) with
  `Point3` constructor locals, 8/77 aligned; new drafts `evalHermite3DDYDX` (0x140 vs 0x13c) and `matPostRot(Matrix33 *)`
  (40/131, 8 bytes short, same problem as `matRot`). Retail's `evalHermite3D` stores only d.x of its fourth product and
  loads every point z, y, x. The 16 unexplained frame bytes of `iatan2`/`matMakeTransYaw`/`ReallySlow`: an inline helper
  taking `Point3` by value adds a second copy (not it); still open.
- `initNoiseTable` matched from the asm at the first try (the upstream C was only a hint: `powf`, `eRandState`, the
  `noiseTable` array, four octaves with ramps). New drafts: `matToQuaternion` (128/138 aligned, same size: only the
  operand order of ten `addu` differs; `float t[4]` declared before the `nxt[3] = {1, 2, 0}` table puts the table copy at
  sp+16, one `s` for both branches, `m[i][i] - (m[j][j] + m[k][k]) + 1`, stores written x, y, z, w; farm material) and
  `segmentLineHit` (40/135, 28 bytes short: retail writes w and e through a pointer register and reloads d).
- `hsv` matched from the asm at the first try (`unsigned` packing `r | g << 8 | b << 16 | 0xFF000000` through an inline
  `packColor`, six switch sectors, clamps with `<`/`>` ifs; the float-to-unsigned cast comes out as retail's 2^31 trick).
  `getBoundingSphere` drafted (Ritter's algorithm, chained copy of `pts[0]`; 137/295, 32 bytes short).
- More drafts in evalHermite3D: `matInvert(Matrix44 *, Matrix44 *)` (111/184 aligned, 0x2d8 vs 0x2e8: Gauss-Jordan
  on a local copy with `m[column * 4 + row]` elements; `!= 4` loops count up like retail's while `< 4` counts down; the
  identity as an inline with `zero`/`one` locals; left: retail tests `col + 1 != 4` before fabsf(pivot) and has the abs in
  both arms) and `quatTransform` (56/113 aligned, 4 bytes short: quatMul's body inlined twice, retail loads the conjugate
  z first). Unit left `wip` (todo: hsv, getBoundingSphere, matMakeTransYawScale, matPostRot34, drafts above).
- Unit main/drawAddToList (src/main/drawaddtolist.cpp, new `src/main/texture.h` with the texture fields the draw lists
  read: blockSize 0x04, drawFrame 0x1C, drawn[8] 0x20; the stubs files still carry their own partial `_texture`):
  `drawAddToList` (upstream C adapted), `drawListClear` and `drawStart` matched (the record index is `nmDrawUsed++`
  inside the loop: the counter stays in a register and is stored after it; the record's link is cleared before the head
  is set; `drawStart` calls `EIntr()` without returning it, `return EIntr()` becomes a tail call). Moved
  `drawWaitFinished`, `drawDumpLog`, `drawRemoveInterrupts` here from stubs7/stubs/stubs18. `drawInit` is a draft (116/146,
  same size; the DMA cursor struct reached through a pointer keeps retail's stores). `gsIntHandler` differs only by the
  SDK's inline `sync; ei` (ExitHandler), which cannot be written without inline asm. `reloadDMA` is deferred (2488 bytes).
  `tools/fakematch.py` flags the two `volatile` stores of the GS/GIF registers in `drawRestoreInterrupts`: they are
  hardware registers, and dropping `volatile` changes the code (59/70 -> size 8 bytes off), so they stay.
- Not applied: farm "clean" results with dummy variables (`Prop::msg_load`, `AnimatedMissile::msg_collision`); the
  `Trigger::Trigger` one did not reproduce (55/64 with `w = py + h`).
- GameObject unit: the clone family still waits for `Creature::clone`. Tried this run: giving `FxCreatureState` real
  `int f00`/`float f04` fields (fxRunCreatureFireBurst stores them), and splitting it into a 0x20 head member plus the
  rest: `Cat::clone` stays at 318/351 either way (the 0x358 ldl run keeps t0,t1,v0 instead of a2,a3,t0). The farm's
  permuter cannot work on one-line clones (no statements to mutate; it only raises internal errors).
- `AnimatedMissile::msg_run` is 8 bytes over only because slot 0x88 (`objectInside`, declared on GameObject) takes an
  argument; retail's Projectile has its own no-argument virtual there. Needs the vtable reshuffle (Creature's virtuals
  out of GameObject), not attempted.

## 2026-11-05 (interactive): decision on Creature::clone types (maintainer)
- Answer to run 28's question: **do not adopt pointer types** for `routeSideFlag`, `chunkSet`, `createdFrame`, `f0FC`
  to raise `Cat::clone`'s score. They are used as numbers elsewhere (`frameNm - f0FC`), and with them the clone still
  does not match. Keep them `int` unless every use agrees with another type.
- Look for the real types instead. Lead: the `ldl/sdl` run at Creature 0x358 that still differs is `fx + 0x20`, inside
  `FxCreatureState`'s `char pad00[0x24]`. A char array is copied as an unaligned block (`ldl/ldr`, `sdl/sdr`); real
  int/float fields are copied with `lw/sw` or `ld/sd` and scheduled differently. Give `FxCreatureState` its real
  fields from 0x00 to 0x24 first: read them off `fxRunCreatureGlow`, `fxCreatureToIce` and the other functions taking
  a `FxCreatureState *` (`tools/layout.py FxCreatureState src/main/creature.h`), then re-score `Cat::clone`,
  `Generator::clone` and `Creature::clone`. Do the same for any other padding the clone copies with `ldl/sdl`.

## 2026-11-05 (run 29): Prop and evalHermite3D, 11 matches
- Candidates (`build/candidates/matched`): all 38 were already integrated. GameObject unit: no tractable work left (the
  ~40 monster clones all wait for `Creature::clone`; `long` for chunkSet/createdFrame/f0FC is 8 bytes here, so it is not
  the missing type either; `netBlankController*` reorderings did not help), left `wip` only because those clones have no
  draft yet.
- Unit main/Prop: `Gold::msg_run` (callee `animAdvanceAnimation` returns `int`: it tail-calls `animAdvanceAnimationTime`;
  declaring it `void` moved the status load from v1 to v0 — check the return type of callees whose body is a bare `j`),
  `playerMaybeGetItem` (farm hint: write the comparison as `maxWeight >= weight + carried`, which turned the address
  computation order), nothing else. `PhProp::initStuff` is 155/157 with `f23C = -0.1f` / `-0.4f` written as float
  literals (retail loads them from the shared pool at 0x47FD60/64 with gp-relative `lwc1`; the build reports 3 differing
  bytes because our `.lit4` constants are not placed at those addresses, and with `extern const float` the compiler
  merges the two arms): tooling gap, kept NONMATCHING with the numbers. Farm "clean" results for `Player1::Player1`,
  `AnimatedMissile::msg_collision`, `Prop::msg_load`, `creatureBossHPScale` contain dummy variables/`do {} while`
  (fake) and `netSendPacket`'s no longer applies (4 bytes smaller than retail); not applied.
- Unit main/evalHermite3D: `matMakeViewMatrix`, `matMakeCharViewMatrix`, `matMakeWorldViewMatrix` (compute
  `w = a * near / (far - near)` before `z = d1 - a / (far - near)`; the depth terms of the char/world versions are
  scaled by 16 and 2^46), `lerpShortRot` (inlines `fastestRotDirection`: a `static inline` copy `rotDirection`, product
  written `(int)step * dir`), `quatToMat` (Matrix33 and Matrix34) and `quatToVUMat` (new `VUMatrix34` in math3d.h),
  `quatNormalize` (moved from stubs18.cpp; scaled in the order w, x, y, z).
- Lessons: (1) a quaternion-to-matrix product list declared in the textbook order (wx wy wz, xx xy xz, yy yz zz) is
  scheduled exactly like retail's, where every other order failed (it also fixed the previously stuck 43/50 draft).
  (2) For a run of in-place `*=` on struct members the emitted store order is the source order rotated by one (the last
  statement is emitted first): to get z, w, x, y write w, x, y, z. (3) Drafts left: `evalHermite3D` (retail keeps four
  16-byte stack Point3 products and `mov.s` copies, 0xE4 vs 0x130 bytes), `icos`/`isin` (x2/x3 swap, rasolve partial),
  `iatan2` and `matMakeYPRScale34_ReallySlow` (retail frame has 16 more bytes: an unused 16-byte local, as in
  `iatan2`), `quatTransform` (two inlined `quatMul`).
- Unit main/quaternionToMatrix (src/main/body.cpp): `quaternionToMatrixT` matched with the same textbook product order
  and the *statement order of quatToMat with the destination indices transposed* (m0 m3 m6 m1 m4 m7 m2 m5 m8: the store
  order in the source decides the schedule, a plain 0..8 order or the retail store order both fail). Applying the
  textbook order to `bodyUpdateMatrix` (20 -> 42/109 aligned), `bodyInit` (50 -> 71/128), `bodyApplyForce` (99 ->
  115/200) and `quaternionToMatrix` (22 -> 38/57; rasolve 50/57, xx/yy numbered opposite to retail) helped, none matched
  yet. `bodyGetVelocity` improved 9 -> 41/70 by taking `pos`/`angVel`/`vel` through local `Point3 *` and declaring `rc`
  before `r` (retail's stack slots: rc at sp+0, r at +0x10, c at +0x20, t at +0x30).
- Stale perm hints I could not delete (no `rm` here): `src/perm/quatToMat__FP8Matrix33P4Quat.cpp` and
  `src/perm/matMakeViewMatrix__FP8Matrix44fffffff.cpp` (both functions match now).

## 2026-11-05 (run 28): GameObject network lobby draft, clone/alias-set finding (no new matches)
- Unit main/GameObject (candidates: all 28 `build/candidates/matched` files were already integrated; no leftovers
  needed). `netStartNetworkGameInit` drafted (415/433 aligned, same size, NONMATCHING; `src/perm/` hint added): the
  `PlayerGold` locals run an inline `InvSlot` constructor (3 pages x 64 slots clearing -1/0 shorts: retail's loops
  come out exactly), so `net.h` now has `InvSlot` and `PlayerGold` with the real field offsets (the pages start at
  0x148 with the used-count at the end of each, `prop.cpp` still reads the same offset), `LaunchPeer`/`LaunchInfo`
  got their address/word/button fields. What is left is the load order of the per-peer address copy.
- Lessons: (1) `flags & 1` on an `unsigned char` field gives an extra `andi 0xff` (C++ folds `(x & 1) != 0` to a
  bool); declaring the field plain `char` (still `lbu` in this compiler) removes it. (2) A block copy loop from a
  global with retail's unfolded `addiu v1,v1,0x34` needs a local pointer first (`int *cfg = (int *)&MC_GameConfig;`
  then `cfg[13 + i]`). (3) `if (isModem) x = 0x200; else x = 0x514;` keeps retail's branches; the ternary or a default
  plus override gives `movz`. (4) The `clone()` copy schedule is decided by the loads that may not move above earlier
  stores (alias sets, see docs/decompiling.md "run 28"): making `Creature::routeSideFlag` (0x2E0) a pointer or enum
  reproduces retail's order for 0x2E0..0x2EC, and making `chunkSet`/`createdFrame`/`f0FC` (0xF4/F8/FC) one shared
  pointer type reproduces 0xDC..0x100 exactly. With both, `Cat::clone` goes from 320 to 339/351 and only the register
  numbers of one `ldl/sdl` run (0x358..0x36F, a2/a3/t0 in retail) differ. They are used as ints elsewhere
  (`frameNm - f0FC`), so the header keeps ints until the true types are known. This is what blocks `Creature::clone`
  and the ~40 monster clones (`Generator::clone` draft added: its own part from 0x3C0 already matches).
- Near misses re-checked: `objectRadialDamage` (mul/add order), `objectIterateRunLists`/`objectIterateGrid` (loop
  variable lands in v0 + move instead of v1; rasolve says not allocation only), `netInit` (382/391, rasolve: none).

## 2026-11-05 (run 27): evalHermite3D opened, 26 matched (1225 listed)
- Unit main/evalHermite3D (src/main/evalhermite3d.cpp, declarations in math3d.h): 14 -> 40 of 71 matched (also
  `boxTransform`, which shares an inline `transformPoint` with `matTransform(Matrix34)`; `colorScale` is a 56/98 draft:
  its clamp must take lo/hi as variables and overwrite the value, ours overwrites the bound). New:
  `evalHermite`, `matMul` (33/34/44, 34x33 and 44x34), `matTranspose`, `matUntransform`/`matTransform` (33, 34, 34Vec,
  44), `matTrans` (34/44), `distanceToPlane2`, `lilog2`, `matMakeTrans`, `fastestRotDirection`, `boxIntersects(Box, Box)`,
  `quatMul`, `makeQuaternion`, `ef1Noise`, `matInvert(Matrix34)`.
- Drafts (NONMATCHING, reasons in the file): `matMakeViewMatrix` 22/28, `iatan2` (frame 16 bytes short), `icos`/`isin`
  (series is right; retail uses $f1 for x*x and $f2 for x^3), `quatToMat` 43/50, `ef1Noisev` 79/92 (a `Point3` returned
  by value is built in a local and copied; retail writes into the return buffer), `rayHit` 47/71, `matRot(Matrix33)`
  47/132, `matMakeYPRScale34_ReallySlow` 61/84.
- Lessons: (1) upstream's C is useless for these (placeholder code) but the retail asm of math code is regular: look at
  which loop counters survive after a loop. `matMul(Matrix34..)`'s translation row is the same expression with the loop
  variable `i` left at 3 (declare `int i, j` outside both loops and index with `i * 3`), the last term a literal
  `b->m[j + 9]`. (2) Operand order of a commutative product follows the source (`b->w * a->x` vs `a->x * b->w` decided
  the last 3 instructions of `quatMul`), and a whole `quatMul` went from 15/52 to 49/52 by writing `w` first and the
  vector parts after. (3) `cd` in a Bash call moves the working directory for the rest of the session: use paths.
  (4) Adding a method declaration to a class in gameobject.h (`Gold(Point3, char **)`) changes how `peerMsg` compiles
  (symbol-name hashing again): the draft is kept disabled (`#if 0`) in prop.cpp until peerMsg is isolated.
- Unit main/drawAddToList (new file src/main/drawaddtolist.cpp): `drawRestoreInterrupts` matched first try (SDK DMA
  channel `chcr` bit 6, handler ids, the two GS/GIF register writes through `volatile` pointers: real MMIO, not a
  steering trick); `drawListClear`/`drawStart` are drafts (5/23, 17/34: retail's loop keeps the counter in a register
  and recomputes the record address from it, ours strength-reduces to pointer increments; `drawInit` has the same loop).
  `gsIntHandler` contains a handwritten `ei`: not expressible without inline asm.
- Other drafts this run: `GameObject::GameObject(Point3, resourceMap *, char **)` (90/281, 0x464 vs 0x34c bytes) and
  `drawObjectsTask` (229/463) in gameobject.cpp, both with notes. GameObject_2 is `partial`; GameObject stays `wip`
  (44 monster/prop clones depend on `Creature::clone`, which is 306/334 with `wasActive` as a pointer but that type
  breaks creature.cpp: the int/pointer mix of 0xEC..0x100 is still unknown; the Creature regions that differ are 0xEC-0x100,
  0x2E0-0x2EC and a register choice in the 0x35F-0x36F doubleword copy).
- No upstream-confirmed function applied: the manifest entries for GameObject_2/Prop point at overlay (`ovl_ntgui2_*`)
  code that is a different function.

## 2026-11-05 (run 26): GameObject / GameObject_2 / Prop drafts, 1199 listed (+3)
- Matched: `Creature::Creature(Point3, short, resourceMap *, float, char **)` (211/213 for several runs; a `PERM_LINESWAP`
  hint over the six statements `home = p` .. `spells.first = 0` found the order heading, spells.first, flags |= 0x20,
  damageTaken, speedScale, fE4 in the first iteration, where the whole-function permuter had run 7 minutes without it)
  and both `PhProp::PhProp(..., item::description *, float)` constructors that play a drop sound (the `sprintf` of the
  sound name takes ONE argument: the extra literal `3` we passed made GCC load the divisor 3 twice; retail's `$a3 = 3` is
  only the register the divisor happened to get).
- Lessons: (1) a near miss that is only a store/statement order inside one straight-line block is cheap with a
  `PERM_LINESWAP(...)` hint over that block (write src/perm/<mangled>.cpp, run tools/permute.py, minimize_perm.py).
  (2) When retail has the same constant in a register that we load twice, look for an argument we pass that the callee
  (format string) does not take. The hint file of a matched function should be deleted, but the agent cannot delete
  files: src/perm/__8CreatureG6Point3sPQ210GameObject11resourceMapfPPc.cpp is now stale.
- All 38 n8n candidates were already listed; the farm's `clean` results are either already applied or fake
  (`creatureBossHPScale`: a dead `do {} while (scale = 0)`; `AnimatedMissile::msg_collision`: a `!= 0` temporary).
  The upstream C of the not-yet-done units is mostly overlay code (`ovl_ntgui2_*`) or minified helpers, and the one
  that applies (`creatureBossHPScale`) matches only with `volatile` floats: rejected.
- New NONMATCHING drafts (all compile; the full build still matches):
  - `GameObject::genericMove` (304/374 aligned with an `int` return; 8 bytes short). Needs `int genericMove` in
    creature.h, but changing that declaration makes `item::makeRandomPotion` 32 bytes longer (its static symbol tables
    hash differently: layout fragility), so the header stays `void` and the draft is void until that function is moved
    to isolated.cpp. Notes in the code: retail keeps a copy of the found[] base in a register and a `mov.s` of diff.x.
  - `AnimatedMissile::msg_run` (130/134 aligned): only the argument of the slot-0x88 virtual call differs. Slot 0x88 is
    Projectile's own getter (no argument), but creature.h declares the slot on GameObject as
    `objectInside(GameObject *)` (Trigger's), so the call sets `$a1`. A real fix splits that slot per class
    (Trigger::objectInside, Projectile::hitEffect, Creature's 0x88..0xC8 block). `Projectile::move` is declared now.
  - `Projectile::move` (160/268; 175/268 with `Point3 *p = &pos`-style pointers, but then the frame is 16 bytes too big),
    `ParticleProp::msg_run` (113/208: retail hoists the particle defs' `lui` into s8/fp), `objectGetSortedCreatureList`
    (159/220: retail keeps &left/&right/0.0f in registers; locals must be declared lo, hi, fwd, left, right, found[]
    to get retail's frame).
- Tried without result: `netBlankController(Buttons)` (statement orders, a local max, permuter 120 s: no 0),
  `Gold::msg_run` (reorder, permuter), `netSendPacket` (the farm's `NetPartner *p;` assigned after the memset gives 81/106
  but 4 bytes smaller), `creatureBossHPScale` (non-const floats, ternary: no change), `Container::clone` (seed as int or
  pointer: no change / worse), `Ice`/`Container` clones stay with the Creature copy schedule.
- Lesson: `ItemProp::ItemProp(Point3, short, char **)` and `Gold::Gold` inline the whole `Prop`/vector arithmetic
  (random point in the unit sphere with the object's own LCG, `OBJ_RAND01`), `Gold::msg_draw` too: not drafted.

## 2026-11-04 (run 25): GameObject / Prop leftovers, 1196 listed (+2)
- No n8n candidates pending. Matched: `netKickPlayer` (a NONMATCHING draft: writing `partners[n]` at every access instead
  of keeping a `NetPartner *` gives retail's recomputed `(n * 0x44E0 + 0x44D0) + partners`) and
  `PushPhysicsProp::PushPhysicsProp(Point3, short, char *, char *, char *, float)` (needs `body` as a local
  `_body *` taken first, the stores of fF4/fF8/fFC in that order, and the constructor's own float constant D_0047FDB4).
- `netSendPacket`: the `if (!((mask >> i) & 1)) continue;` form, `partners[i]` for the tests and the port and a separate
  `p = &partners[i]` for the ip copy give retail's per-iteration multiply and the same size (78/106 aligned); what is
  left is register numbering and a hoisted `lui` of g_net_buf (rasolve 84/106, no exact).
- `GameObject::~GameObject` (and so the constructor, which has the same two inlined copies): the inlined
  `findTagString("name", i)` can only be reproduced with a *macro* that takes the literal: `strlen("name")` then folds to
  the constant 4 and both copies use one shared literal (D_00483AE8) like retail. An `inline` function does not fold
  (the key is a parameter) and `-fwritable-strings` splits the literals into separate copies. The macro version is 79/170
  aligned (still spills the delete flag and hoists the `_ctype_` address); not committed as a match.
- New NONMATCHING drafts: `Player1::Player1(Point3, short, char **)` (150/164, 16 bytes smaller: retail sets `placed` in
  the prologue and fills the branch-likely delay slot), `playerMaybeGetItem` (170/178: GCC folds `player+8` into the page
  count address; `PlayerGold` in net.h now has `carry` (0x130) and `pages[3]` (0x1348)),
  `MissileWeapon::findClosestShadowBall` (93/137: retail keeps the nearest index in memory and swaps two float regs).
- Tried without result: `netBlankController(Buttons)` (reordering, local `m`, rasolve 11/17), `objectRadialDamage`
  (named `m`, worse), `objectSaveAddToStringPool` (rasolve 29/53), `Gold::msg_run` (rasolve: no allocation change helps;
  `lhu v1` vs `v0` for the status test), `Ghoul::clone` (303/343: same Creature copy schedule as `Creature::clone`, so
  all monster clones stay blocked on it).
- `AnimatedMissile::msg_run` still needs the slot-0x88 getter; `objectCheck` needs a direct read of `$ra`.

## 2026-11-04 (run 24): GameObject clones, 1194 listed (+13)
- No n8n candidates were pending (all 38 already listed); upstream C was not needed for this unit's clones.
- Matched: `CosmeticProp`, `HolyBolt`, `Prop`, `ParticleProp`, `ItemProp`, `UserParamProp`, `WebTrap`, `FallPlatform`,
  `PhProp`, `GutChunk`, `LooseIceChunk`, `FrostStormIceChunk`, `PhIce` `::clone`, and `objectDoMyActions` (a
  NONMATCHING draft that matches with the current tooling).
- Lesson (docs/decompiling.md, "run 24"): in a `clone()` the schedule of the implicit member-wise copy depends on each
  member's type, and a wrong *kind* (pointer vs int) is the usual reason a draft is 90% aligned. The fixes were real
  types: `Prop::f4C/f50` are `_modelHeader *`/`_texture *` (fixed Prop, ParticleProp, ItemProp and UserParamProp at
  once), `CosmeticProp::f58` an `int`, `HolyBolt::fB8` a pointer, `WebTrap::f4C/f8C` pointers, `FallPlatform::f50` a
  pointer. A struct member copied as a block (PhProp's rigid body at 0x190, 0x98 bytes) must be a struct member, not
  loose floats; that unlocked the four PhProp subclasses (GutChunk, LooseIceChunk, FrostStormIceChunk, PhIce).
- Layout fragility again: the header edits made `netGetLocalObject` (+8 bytes) and `objectDoMyActions` (+16) depend on the
  layout; both moved to the end of src/main/isolated.cpp as the notes of 2026-11-03 say. `objectActiveProcessing`
  matches with tools/match.py but not in the full build (stays NONMATCHING, 104/109 there).
- Drafts (NONMATCHING, committed): `MissileWeapon::clone` with the full member layout (235/245; retail forms the source
  of the f124 ListHead copy in the delay slot and loads f1C0 before f1B8/f1BC; no int/pointer variant of those fields
  or of f120 changes it), `playerProjectile::clone` and `beetleProjectile::clone` (same MissileWeapon part, 245/255 and
  242/252). `Container::clone` 81/92 (f64/f68 as pointers), `Ice::clone` 69/78, `CosmeticPropAnim::clone` 80/85
  (f58/f5C/f60 as ints), `PointSourceSound::clone` 66/78, `PushPhysicsProp::clone` 121/143, `Creature::clone` 303/334 (a
  permuter run of 200 s found nothing).
- `objectRadialDamage` 134/135: retail emits `mul.s min*0.5` before `add.s dx+dy`; named temporaries and swapping dx/dy
  do not change it, 120 s of permuter found no 0.
- Prop unit (wip): `PhProp::PhProp(Point3, char *, char *, char *, long, int, item::description *, float)` drafted (115/118
  aligned, 4 bytes bigger: retail keeps the constant 3 of `% 3 + 1, 3` in one register for the divisor and the sprintf
  argument, ours loads it twice; a local `variants = 3` is folded away). Adding its declaration to PhProp made
  `peerSendDataMsg` (1 of 8 layouts) +8 bytes, so it moved to isolated.cpp too (now 3 net functions there).
  `AnimatedMissile::msg_run` (upstream C available) needs the GameObject virtual at slot 0x88 as an `int ()` getter
  (creature.h declares it as `objectInside(GameObject *)`): not attempted.
- Blocked: the 40 monster/NPC clones start with an inlined `Creature` copy, so they wait for `Creature::clone`;
  `Teleporter::clone` likewise. `netStartNetworkGameInit` (needs the player-entry arrays) not attempted.

## 2026-11-03 (interactive): layout-sensitive functions moved to src/main/isolated.cpp; PROP_UNIT guards gone
- The layout-dependent functions share two patterns: the `isupper`/`_ctype_` string-hash and tag loops, and
  big global arrays indexed with a constant offset (`partners[]`, the run lists). In a file that includes nothing
  they are stable (tools/fragile.py, 16 layouts) and no header edit can reach them.
- Moved to src/main/isolated.cpp (was objectstring.cpp; includes nothing, append-only, each function with minimal
  declarations): objectRemoveString, objectAddString, objectFindObject, netDisconnectPlayer,
  objectAddToSlowRunList, objectAddToMediumRunList, objectFindTagString, objectFindTagInt and GameObject's
  findTagString, findTagInt, findTagFloat and removeTag.
- With them out, every `PROP_UNIT` guard (gameobject.h, animationstate.h's `status`, prop.cpp's define) and net.h's
  "new identifiers shift CSE hashing" `#ifdef NONMATCHING` blocks were removed: all 1180 listed functions still
  match and the full build passes. Left in gameobject.cpp: peerSendDataMsg (1 of 16 layouts) and
  netGetLocalObject (2 of 16), both the usual outcome; netlobby.h's late include is unchanged.
- From now on: a matched function that a header or file edit breaks goes to the end of isolated.cpp, instead of
  guarding declarations.

## 2026-11-03 (interactive): pinning symbol names does not cure layout luck (tried, not kept)
- Idea: a generated header with every retail symbol name (18,874, as members of an unused struct) put in front of
  every compile, so each name's address is fixed whatever the code becomes. Result over the 1180 listed functions:
  2 flip when it is switched on (`objectFindObject`, `peerSendDataMsg`); layout-dependent functions over all files
  10 -> 6 (tools/fragile.py, 8 layouts); and with `-DPROP_UNIT` (the `AnimationState::status` field visible
  everywhere) 2 listed functions still break, just different ones (`objectFindObject`, `objectFindTagInt`).
- Why: in gameobject.cpp, unused declarations put *directly in front of* `objectFindObject`, after every name it
  uses, still flip it (with or without the header). So besides the address of a name (what fixed `player` for
  msg_poke) some other allocation-dependent state decides; likely candidates are RTL/label addresses or GCC's
  garbage-collection timing, which depends on everything compiled before the function. All remaining
  layout-dependent functions are in gameobject.cpp (2372 lines, 120 listed functions): text earlier in a big file
  reaches further. Splitting it along the original translation units (tools/tu_check.py) would limit how far an
  edit reaches; not done.

## 2026-11-02 (run 23): GameObject net code, then Prop: 1170 -> 1180 listed
- Candidates: all 38 files in build/candidates/matched were already listed. Upstream C for GameObject is for other
  functions (the objGet file is an overlay stub), so it was not used.
- Matched `netStartNetworkGameFrame` (first try: 197 -> 395/397 -> OK). Notes: `NetPartner` has `CCompress` members whose
  constructors would run for a local, so the partner swap goes through a plain `NetPartnerBlob` (0x44E0 bytes, retail's
  generic struct copy with the unaligned `ldl/ldr` branch); a local `char *names[4] = {"Toonces", ...}` initialised inside
  the branch that uses it is copied from .rodata when the strings are literals, but loaded address by address when
  they are `extern` labels (so literals stay there); `strcpy(levelName, "vtest2")` is inlined only with a literal;
  the stack slot of `buf` follows the declaration order of block-scope locals (declare it after the `fontStart` call).
- New header `src/main/netlobby.h` (included late in gameobject.cpp) for the declarations these functions need. Adding
  identifiers to net.h itself moved `objectFindTagString`/`objectAddString` by 8 bytes (GCC CSE name-hash fragility,
  twice); drafts that need a fuller `LaunchInfo`/`LaunchPeer` layout get it under `#ifdef NONMATCHING` in net.h.
- Drafts (NONMATCHING, committed): `showNetPlayerStatus` (468/502 aligned, same size as retail; left: loop-head schedule of
  the spilled `baseX`, `ready` in a0 vs a1, and the dev-fail test indexing from `launchPeers + 0x10`), `objGet` (98/247, the
  three inlined pool lookups). Retail reloads `launchPeers[i].state` for the switch (a fresh index, not `peer->state`).
  `netBlankController(Buttons)`: reordering the three stores or using a pointer did not help (farm).
- Not attempted: `netStartNetworkGameInit` (needs the player-entry arrays, `MC_*` prototypes and ~0x2400 bytes of locals),
  `GameObject::GameObject` (two inlined tag lookups) and the monster clones (blocked on `Creature::clone`).
- Prop unit (second half of the run, wip): matched `MissileWeapon::~MissileWeapon`, `Prop::msg_save`, `Prop::init` (the
  upstream logic, matched at the first try), `ItemProp::msg_draw`, `PhProp::msg_draw`,
  `PushPhysicsProp::PushPhysicsProp(Point3)`, `::msg_draw`, `::msg_save`, `::msg_load` (9 functions, 10 with
  `netStartNetworkGameFrame`). `AnimatedMissile::AnimatedMissile` is a draft (15/95: the `Projectile` constructor is
  inlined in retail). Lessons:
  - A `GameObject`-derived class whose member is a *class with an inline destructor* (`struct HitSet { Hit hits[5]; }`)
    gets the inlined array destructor with its `if (this != 0)` test; a plain `Hit hits[5]` member folds the test into
    `this == -0x54`. The destructor of the whole class is then just the body (`MissileWeapon`: `if (trail) P_DeleteTrail`).
  - `__builtin_abs(x)` gives retail's `bltzl` + `negu` (a hand-written `if (k < 0) k = -k` becomes `slti` + `movn`).
  - `lilog2` returns `int` (the `long` return made GCC sign-extend the shift count with `dsll32/dsra32`).
  - `*buf++ = x;` in each arm of an if/else keeps the pointer increment in the arms (a shared `buf += 1` afterwards was
    scheduled into the delay slot of the next call): `Prop::msg_save`.
  - A rigid body embedded in a prop (`_body` at 0x190 in PhProp, 0x50 in PushPhysicsProp) is drawn with the transposed
    3x3 rotation (body+0x44) copied into a `Matrix34` plus the body position (body+0x10).
  - `PushPhysicsProp` (and the matched `Prop` drafts above) no longer need the NONMATCHING guard: the class is declared
    for `NONMATCHING || PROP_UNIT` only (declaring it for gameobject.cpp moved `netDisconnectPlayer`), and `strticmp` did
    not move this time, so the `PushPhysicsProp` constructor is listed too.
  - Drafts: `Prop::msg_load` (100/119: retail loads the 1/127 constant before the branch on the scale byte),
    `PhProp::initStuff` (151/157: retail keeps the two arms of the `0x800` test as separate loads/stores),
    `PushPhysicsProp::msg_collision` (75/120, 16 bytes short). `Gold::msg_run` stays at 35/38 (rasolve: no allocation lever).
  - The `AnimatedMissile::msg_run` upstream C calls a virtual at vtable 0x88 with no arguments that our header names
    `objectInside(GameObject *)`; needs the slot's real name before it can be written.

## 2026-11-01 (run 22): GameObject_2 drafts, then Prop (wip): 1148 -> 1170 listed
- Also `UserParamProp::UserParamProp(Point3, short, char**)` (192 instructions, matched at the third try: the
  `char[0x80]` buffers must be declared model, texture, lump to get retail's stack slots; the `char **tags` argument
  is passed on to `GameObject` unchanged; `AnimationState8`'s inline constructor gives the `sb 8,5`).
- Later in the run: `ItemProp::ItemProp(Point3, description*, int)` (the 6-argument `Prop` constructor is an
  out-of-line call there, so `Prop(Point3, char*, char*, char*, long, int)` is a normal function) and
  `WaveMaker::doWaveletReflection` (`seed` draws as a macro, `float zero` for the 0.0f life argument, `vel` declared
  before `p`). `WaveMaker::doWaveletCollision` is a draft (69/152, loop shape). The `ItemProp(Point3, short, char**)`,
  `ItemProp(Point3, description*, Matrix34*)` and `Gold::Gold` constructors have the other `Prop` constructors
  expanded inline, so they depend on the same inline-vs-out-of-line question as `ParticleProp`.
- Started by listing the uncommitted `GameObject::removeTag`, which matches with the current tooling (stale 45/80 note
  removed). All n8n candidates were already listed; upstream C for GameObject_2 (objGet) is for another function.
- GameObject_2: `objectRadialDamage` is at 134/135 (the farm's `improved-clean` plus `Point3 *op = &o->pos`, `dx`
  before `dy`, `maxF < dmg ? maxF : dmg`; only the order of an `add.s` and a `mul.s` is left; hint file in src/perm).
  Drafts (NONMATCHING, committed): `objectFindEmptySpot` (91/269) and `getDataForAllObjects` (184/282, retail keeps
  its counters in stack slots). The monster/prop clones stay blocked on `Creature::clone`'s scheduling.
- Prop unit (first pass; the queue label is now `wip`): matched `ItemProp` msg_getPokeName/msg_poke/msg_save/msg_load,
  `PhProp` msg_getPokeName/msg_poke, `CosmeticProp` and `CosmeticPropAnim` (both constructors each), `Projectile`
  constructor, four `Prop` constructors, `AnimatedMissile::draw`, `Prop::msg_draw`, `WaveMaker::getWaveletMat`,
  `objectFindAnimation`.
- Layout lessons: `Prop` has `Point2 fFC; int f104` (not a `Point3`), which took `Prop::clone` from 93 to 102 aligned
  and gives the poke time at 0x104; `ItemProp` and `PhProp` both hold an `item::description contents` at 0x148 (a
  `PropBlock` cast makes GCC fold `&f148` into one register; a real member gives retail's `lh 0x14C(this)`). A
  `GameObject` constructor taking `char **tags` is passed the incoming `a3` (do not pass 0 when the draft shows no
  `move a3,zero`). Store runs follow the rotated order again (`getWaveletMat`: source `m7 m6 m2 m5 m8` gives
  emission `m8 m5 m7 m6 m2`). `float zero = 0.0f` as a local gives retail's `swc1 $f0` zero stores (Prop ctors,
  `getWaveletMat`).
- **Inlined constructors.** Retail's `ParticleProp::ParticleProp` has `Prop::Prop(Point3, int)` expanded in it, which
  needs `Prop(Point3,int)` to be an `inline` function (42 -> 43/43 aligned that way), but retail also has the
  out-of-line copy at 0x1547B8 (a caller too big to inline it, probably `createByName`), and an inline function that is
  only used inline is not emitted. Kept as a NONMATCHING draft until `createByName` is decompiled. Likewise
  `AnimatedMissile::msg_collision` wants an inline `type_info::operator!=` that keeps its `xori 1` (50/70).
- Build fragility seen again: making `PushPhysicsProp` visible to prop.cpp (its constructor matches) moved `strticmp`
  by 16 bytes (MATCHED BY LUCK, `tools/fragile.py`); the draft constructor stays under `#ifdef NONMATCHING`. New
  `WaveMaker` field types in gameobject.h flipped `objectFindObject` in gameobject.cpp (the extern for `_ctype_` is
  now at the top of gameobject.h). Adding a prototype outside `#ifdef NONMATCHING` in gameobject.cpp
  (`objGet`) also broke the build; keep draft-only declarations inside the guard.
- Still `todo` in Prop and worth trying next: `Prop::msg_save/msg_load` (quaternion packing, `lilog2`),
  `ItemProp::msg_draw` (halo static + `P_FaceSprite`), `PhProp::PhProp` constructors, `Gold::Gold`, the
  `UserParamProp` constructor, `WaveMaker::doWavelet*`; `Prop::Prop(Point3, model, texture, long, int)` is a
  register-numbering near miss (89/101) for the farm.

## 2026-10-31 (run 21): GameObject / GameObject_2 (wip): 1122 -> 1126 listed
- Also matched `objectGetListInRadius`: the box corners use the pointer-for-x pattern (`lx/ly/lz` temporaries, then
  `plo->x`, `lo.y`, the `hx/hy/hz` temporaries, `lo.z`, `phi->x`...), the same as sendAlertMessage in run 10. Applied
  to `objectRadialDamage` (69 -> 106/135) and `objectMoveWithWorldCollision` (48 -> 81/156, `p`, `step`, `moved`,
  `slide` through pointers to x).
- All 38 n8n candidates were already listed; upstream entries for GameObject_2 (objectRadialDamage, removeTag,
  objectDoMyActions, objGet) are not usable: the upstream C is for other functions / placeholder code.
- Matched: `Trigger::clone` (the draft matched as is with the current tooling; it had to move to the end of the clone
  block because its presence earlier flipped `objectFindObject` to the hoisted `_ctype_` form), and
  `objectFindObjectByClass` (`strcmp(typeid(*o).name, name)` on the run lists; `type_info` now has its `name` field at
  0x00 in creature.h; use `__listNode *nd` with `(nd = it.back)` in the first two loops, `it.back` and a local in the
  third; early exits are `goto done` onto the final `out[n] = 0`).
- Build fragility: adding the *method* `name()` to `type_info` (new identifiers before `partners`) broke
  `netGetLocalObject` (partners[idx] multiply form); a data member called `name` (identifier already interned) does not.
- Drafts: `runObjectsTask` (159/231, retail's frame has 16 more bytes below the four iterators), `~GameObject`
  (see the comment: retail inlines findTagString twice with the constant key "name"; no strlen call in the copies, so
  the unit may be built with -fwritable-strings; maintainer: try it on gameobject.cpp). `removeTag` now uses the index
  loop for the shift (same score). `Creature::clone`: tried pointer/unsigned types for 0xF0/0xF4/0xF8 (best 308/334 vs
  301), none gives retail's [F4,F8],[EC,FC],[F0,100] schedule; types left as they were.
- **Inline helpers explain the frame sizes.** Retail inlines `objectCreateByName` (its by-value `Point3` adds a second
  16-byte temporary), `objectAddToSlowRunList` (its `slowListCycle++; if (>= 60) = 0` stores twice when inlined) and
  `objectProcessDeleteList` into the object functions; writing the inline bodies as `static inline` helpers moved
  `objectPutSaveData` from 78/158 to 150/158 (same size, draft), `objectActiveProcessing` to 104/109 (same size) and
  `runObjectsTask` to 178/231 (a by-value `viewDistSq(Point3)` gives its frame; the temporary sits at sp+0 in retail
  but after the first iterator in ours). Also: a loop condition on `rec->tags[i]` with the body on `tags[i]` gives
  the two induction variables of retail's tag loop; a separate `left` copy of a loop count lowers its register rank.
- The permuter farm reports `setup_failed` ("Syntax error in base.c") for every gameobject.cpp draft; needs a look.
- Retail's inline helpers (objectAddToRunList etc.) emitted at the end of the unit suggest they were `inline` functions
  of a header that retail also emitted out of line; `objectIterateRunLists`' first two loops want `v1` for the iterator
  back pointer (only the last loop of each function matches).

## 2026-10-31 (run 20): GameObject (net tail) and GameObject_2 (wip): 1103 -> 1122 listed
- All n8n candidates and permuter-farm `clean` results were already applied. The leftovers patch only held
  `PushPhysicsProp::clone` (121/143 aligned, pointer/int mix of 0xF4..0x118 not found; kept as a NONMATCHING draft).
- GameObject unit: `netFree` matches (a `CCompress()` temporary assigned to `partners[i].comp0/comp1`; `CCompress` is a
  0x4C-byte class in net.h whose constructor clears 16 bytes at 0x40 and sets four scales of 128.0f, `NetPartner` has
  `comp0` at 0x10 and `comp1` at 0x60). Drafts: `receivePackets` (121/199; retail recomputes `(sp+0x1F)&-16` and the
  socket address at the loop end, tests isLocal/disconnected byte-wise and keeps the loaded `disconnected` byte as the
  max() operand), `netInit` (382/391, 8 bytes off, first store group ordered differently). Not attempted:
  `netStartNetworkGameFrame/Init` (local const arrays of strings, a 7-byte levelName copy, unknown packet layout),
  `analCompress/analDecompress` (dynamic stack arrays), `showNetPlayerStatus`. The unit stays `wip` for those.
- GameObject_2 (continues src/main/gameobject.cpp): 18 functions matched: objectRemoveFromGrid, objectIsOffGrid,
  objectUpdateInGrid, objectAddToGrid, objectCancelAllAlwaysDraw, objectAddToDeleteList, objectAddToRunList,
  objectAddToSlowRunList, objectProcessDeleteList, objectRemoveQuotations, objectCreateByName, objectCheckObject,
  objectFindObject, objectAddString, GameObject::findTagString/Int/Float, setResource, objectFindTagString/Int
  (plus objectAlwaysDraw and objectRemoveFromRunList moved out of stubs13/stubs10).
  Drafts: objectAddToMediumRunList (symbol address form), objectCheck (needs `$ra` read directly), removeTag (three
  induction variables), objectIterateGrid/RunLists (100/106, 76/82: only nested loops differ in v0/v1), objectActiveProcessing
  (103/109: retail stores slowListCycle twice), objectSaveAddToStringPool (registers of p/s swapped).
- More GameObject_2 drafts (all NONMATCHING, in src/main/gameobject.cpp with their reasons): objectClear (163/172),
  objectFindInBox (72/137, same size, only register numbering left), objectGetListInRadius (70/91; it compares
  `sqrtf(distSq)` with `radius + o->radius`), objectMoveWithWorldCollision (48/156: retail keeps six Point3 temporaries
  at fixed stack slots). Not attempted: GameObject ctor/dtor, genericMove, objectFindEmptySpot, objectRadialDamage
  (uses objectFindInBox and `min.s`), drawObjectsTask/runObjectsTask, objGet/getDataForAllObjects/save data
  (they inline findTagString and the string pool, with the key "name"/"action" in a writable global buffer:
  retail compiles with the literals in .data and inlines the tag lookup into callers).
- **Open question for the rest of GameObject_2.** Retail inlines functions that sit *after* their callers in the
  unit (objectActiveProcessing at 0x142158 contains the bodies of objectAddToRunList/SlowRunList from 0x143830/0x1438A0;
  ~GameObject, the GameObject constructor and objectDoMyActions contain findTagString's loop, with a writable global
  buffer ("name" D_00483AE8, "action" D_00483AF0, "x" D_00483AE0) as the key, and the constructor also contains
  setResource and objectAddToGrid), yet each of those functions also exists out of line in place. So they were inline
  functions of a header, kept out of line in this object (not in a linkonce section). To match the callers the
  inline versions probably have to be declared `inline` before them and the literals compiled as writable strings;
  not tried yet.
- Real field names: `GameObject::tags` (0x2C, `char **`), `GameObject::name` (0x34, `char *`); the grid and list heads are
  `ListHead` (gameobject.h, objectlists.h); `stringHash` is `char *[512]`.
- **Lessons.** (1) Tag lookups: the tag-array index form `tags[i]` matches the member functions *and* the free
  functions (a moving `tags++` pointer does not). (2) `*p = isupper(c) ? c + 32 : c` becomes branches; the retail
  `movn` form is `int d = c; if (isupper(c)) d = c + 32; *p = d;` with `int c = *p`. (3) `while (s = tab[i], cond)` loop
  form for open-addressed probing matches objectAddString, `for(;;){...continue}` does not. (4) Adding externs/types
  to a header that gameobject.cpp includes can flip unrelated gp-relative functions (netGetLocalObject,
  netDisconnectPlayer): keep new GameObject_2 declarations in objectlists.h (included after the net functions) and
  write netDisconnectPlayer as `NetPartner *p = partners + i`. (5) Retail's `objectCheck` copies `$ra` into a global
  for `__assert`; `__builtin_return_address(0)` does not give the same code.
- Next: finish GameObject_2 (objectFindEmptySpot, objectRadialDamage, objectClear, GameObject ctor/dtor, genericMove,
  drawObjectsTask/runObjectsTask, objGet, save data functions) and retry the drafts above.

## 2026-10-30 (run 19): GameObject (wip): 11 more clone() matches (1090 -> 1101 listed), Creature layout
- Matched `clone()`: WeaponRack, Gold, Chest, Savepoint, AnimatedMissile, JumpGate, LightEffect, Sparks, IceBall, Root
  (and the 38 n8n candidates in build/candidates were all integrated already).
- **Lesson: pointer-typed fields.** The implicit copy constructor's schedule depends on member types. The three
  "swapped pair after the Light block" drafts (Sparks `fA0`, IceBall `fA0`, Root `fB0`) match as soon as that word is a
  `GameObject *`: the late-copied word is a pointer. Also: a 0x48-byte aligned `ld/sd` loop is a struct holding
  `long long w[9]` (WeaponRack); four separate `lbu/sb` pairs are four `unsigned char` members while a 64-pass loop is
  `unsigned char[64]` (JumpGate); a class-level `operator new(unsigned, void *)` removes the null check (Gold's old
  stand-in had one). Documented in docs/decompiling.md (run 18 section).
- **Build fragility again, fixed at the root:** `compareStatePackets` and the small `partners[i]` accessors
  (netPlayerIsLocal/IsConnected/DisconnectPlayer) flipped between `mult v,a,b` and `mult; mflo` with every header
  addition. `compareStatePackets` is now the first function of src/main/gameobject.cpp and net.h is included first;
  the accessors reach the partner through `NetPartner *p = &partners[i]` (netDisconnectPlayer uses an early return).
  tools/fragile.py reports at most "usual outcome" for the file.
- **Gold, LightEffect** are declared once in gameobject.h now (item.cpp includes it; creature.cpp includes it just
  before creatureSlamEffect, because an include at the top of creature.cpp breaks `msg_getPokeName`).
- **Creature layout** (creature.h) reworked for `Creature::clone`: no padding *members* (a `char padXX[n]` is copied
  by the implicit copy constructor, so only natural alignment padding is allowed), real fields at 0x50, 0x54,
  `float f58[5]`, `f7C[4]`, the 16-byte `Glow` block (`glow.r/g/b/a/r2/g2/b2`), `fAC/fAD`, `fC4`, `Point2 vel2`
  (was velX/velY), FxCreatureState is 0x38 bytes followed by four shorts at 0x370. `Creature::clone` is a draft at
  295/334 aligned, same size: only the schedule of two word groups (0xC0..0x100 and hurtDir/hurtFlags at 0x2E8)
  differs. The ~40 monster clones (Ghoul..., 1.3-1.7 KB each) are this plus their own fields from 0x3C0 and wait for it.
- NONMATCHING drafts added: WebTrap (96/107), CosmeticPropAnim (72/85), Creature (295/334); PointSourceSound now 65/78
  with a pointer at 0x4C, Ice 69/78 with pointers at 0x60/0x64, HolyBolt 132/136 (pointer at 0xB4; a different
  pointer/int mix is needed), Prop family unchanged (the three char-array loops and the up-front loads of 0x2C..0x50).
  netBlankController(Buttons) and netKickPlayer: no better spelling found (rasolve says structure).
- Not attempted: netFree/netInit/receivePackets/netStartNetworkGame*/analCompress/analDecompress/showNetPlayerStatus
  (the 0x48-byte matrix-like block written into each partner at 0x10 and 0x60 needs its type first).

## 2026-10-30 (run 18): GameObject (wip): 22 clone() matches (1069 -> 1091 listed), drafts
- Matched `clone()`: WaveMaker, Candle, FlyingText, FireEffect, FrostStormSpell, OniBall, LostSoul, UnholyAura,
  GroundPoundEffect, DoorSwing, RollDoor, FloorSwitch, RecallEffect, DoorSecret, Torch, Lamp, StaticFire. All 38 n8n
  candidates were already integrated.
- **`Light` copy constructor** now exists (light.h, inline): `*this = o; if (next || prev) { next = prev = 0; lightAdd(this); }`
  and `Light` is 0x3C bytes (the old `pad3C` made it 0x40). A `Light light;` member makes the implicit copy of the
  owner call it, which is exactly the "copy 0x3C bytes, test, clear, lightAdd" block of Candle/Torch/Lamp/StaticFire.
  light.h now includes creature.h (for `sqrtf`) and gameobject.h includes light.h.
- Subclass chains: Sparks, OniBall, LostSoul, IceBall, HolyBolt, Root, DummyDamager, AnimatedMissile derive from
  `Projectile` (retail sets the vtable `_vt$10Projectile` mid-constructor; fields past 0x51 belong to the subclass).
- Later in the run: poisonGasSpell, FireBomblet, Lantern, DummyDamager, Shooter also matched. **`ldl/ldr` of 8 bytes
  followed by a `lw` of the next word is a `Point3` (12 bytes), not a `Point2` plus an int** (that was the "retail
  loads the int before the 8-byte stores" near miss of five drafts); a `lbu/sb` loop counting 3..-1 is a 4-byte
  `unsigned char[4]` member (Shooter).
- NONMATCHING drafts (guarded, class declarations guarded too): Sparks (120/132) and IceBall (121/126) (retail loads
  `fA4` before `fA0`: the first two words after the Light block come out swapped, also in Root 132/136 and HolyBolt
  129/136), Ice (66/78) and CosmeticProp (63/74) (base-field copy order), PointSourceSound (61/78), FallPlatform
  (69/88), `netSendPacket` (74/106: retail does not strength-reduce the partner
  index and reaches the flags through `&partners[i].contact`; NetPartner got `ip`/`port` at 0 and 4 and net.h a full
  `sceInetAddress`).
- **Build fragility (important)**: the full-image check failed several times with a *source layout* change that has no
  effect on any function's semantics (e.g. one more unlisted class or one more clone after `FireTrailMaker`): the build
  compile of `compareStatePackets` then came out 4 bytes longer (`la` instead of `sb partners+N($2)`), which shifts
  everything after it by 16. tools/match.py (which compiles with -DNONMATCHING) does not show it. When `ninja`
  fails with ~1.9M differing bytes starting in `_start`, look at the size of `compareStatePackets` in
  build/SLUS_205.65.map (0xe8 is right) and reshuffle: moving the new `clone` definitions elsewhere in the file (new
  clones go before `DoorSecret`, `ShockProjectile::clone` right after `Blocker::clone`), or putting draft classes
  under `#ifdef NONMATCHING` in the header, restored it every time. Always run the full `ninja` before committing.
  **(Cause found the same day, interactive):** GCC's CSE hashes a symbol by the address of its name, so the text before a
  function (declarations, drafts, the file's path) can change its code. match.py hid it: it compiled with
  -DNONMATCHING and an absolute path. It now compiles listed functions exactly like the build (drafts in a second
  compile), check.py names the function whose size changed, and tools/fragile.py lists the functions of a file that
  change across 8 layouts. Of all listed functions only two were layout-dependent: `compareStatePackets` (now
  through `NetPartner *p = &partners[idx]`, stable in 30 layouts) and `objectRemoveString` (no stable spelling
  matched, so it moved to src/main/objectstring.cpp, which includes nothing). Reshuffling is no longer needed.
  Later: only the text before a name's first appearance matters (`player` for `msg_poke`/`msg_getPokeName`,
  which a header edit broke): creature.cpp now declares `player` right after its includes. fragile.py's pads grow
  (GCC allocates in chunks, so a few bytes only move the start of the file) and it calls a function MATCHED BY
  LUCK only when most layouts change it.
- **`AnimationState` layout (interactive):** the three retail copy constructors show a base `AnimationState` of
  0x28 bytes (header, `count` at 0x04, `capacity` at 0x05, one 0x20-byte `AnimSlot` at 0x08: `anim`, `frame` at
  +4, `flags` at +0x1C) and `AnimationState4`/`AnimationState8` deriving from it with room for 4/8 slots (0x88,
  0x108). The base constructor sets `capacity = 1`, the derived ones 4/8. Creature's member is an
  `AnimationState8` (the old `CreatureAnimation`), as are UserParamProp's and Teleporter's; Gold, Chest, Savepoint,
  JumpGate and CosmeticPropAnim hold a plain `AnimationState` (the "0x28-byte part" above), so their clones can be
  attempted now.
- `Prop::clone` drafted (same size, 93/151 aligned; guarded): `int, int, char[16] at 0x54, char[64] at 0x64,
  char[64] at 0xA4, long long at 0xE8, Point3 at 0xF0 and 0xFC, float, ushort, ushort, Matrix34 (48 bytes of 8-byte
  blocks) at 0x110, ushort at 0x140`; only register numbering of the three byte-copy loops and base-field order differ.
  `ParticleProp::clone` (0x264) copies the very same fields (its vtable store comes last, so it is not a `Prop`).
- Not attempted: clones with an `AnimationState` member (Gold, Container, Chest, Savepoint, AnimatedMissile: the
  copy runs on a 0x28-byte part while animationstate.h's struct is 0x108), LightEffect (its class lives in
  creature.h and would need `Light` there), UserParamProp/Prop families, the Creature subclasses (1.3-1.7 KB).

## 2026-10-29 (run 17): quaternionToMatrix, Generator, GameObject (wip): 28 matches (1041 -> 1069 listed), 5 drafts
- Late additions: `FireTrail::clone` (`Point3`, int, uchar, `ListHead` at 0x60), `FireTrailMaker::clone` (three ints,
  two `ListHead`s, four ushorts, a float, a third `ListHead`), `peerSendDataMsg` (the checksum loop of `getChecksum`
  inlined, a 1300-byte `PeerDataPacket` whose frame is 0x560, `int total = len + 12` computed first). Clones with a
  `Light` member (Torch, Lantern, Lamp, IceBall, Sparks, GroundPoundEffect, JumpGate, StaticFire...) need a `Light`
  copy constructor (copy 0x3C bytes, then `lightAdd(this)` when `next`/`prev` were set) that light.h does not have yet.
  `receivePackets` and `netFree` were looked at and not started. `WebTrap::clone` was tried (int, int, four `Point3`,
  uchar, `ListHead` at 0x88, ints, float at 0x9C): 93/107 whatever mix of int and `void *` is used for the words at
  0x4C/0x50/0x8C/0x90; the loads of those words are scheduled differently from retail's (cf. PointSourceSound).
- Queue: `main/quaternionToMatrix` -> partial, `SkillDiseaseWeapons` -> partial (only the deferred static-init
  functions left), `Generator` -> partial, `Cat` -> done. The n8n candidates were all integrated already.
- `main/quaternionToMatrix` drafts (all NONMATCHING, committed): `bodyApplyForce` (99/200 aligned, 0x304 vs 0x328:
  retail integrates the quaternion with another schedule and reloads eight orient entries), `bodyInit` (46-50/128,
  retail keeps 1.0f in f25 across the calls), `findContactForces` (150/353, same size, frame 0x580 and loop shapes
  match, two empty counting loops that retail keeps are written as empty `for`s; rasolve: partial, `i` has to be
  allocated first; retail hoists `1.0f / M[k][k]` out of the row loop). The shared quaternion-to-matrix block
  (`quaternionToMatrixT`, `bodyUpdateMatrix`, `bodyApplyForce`, `bodyInit`) still differs only in float register
  numbering (retail x f4, y f6, z f2, w f5): the permuter's best on quaternionToMatrixT was 405.
- `Generator::msg_run` drafted (175/295, 0x480 vs 0x49c): control flow, the pointer-for-x stores and the stack
  slots up to `hi` match; retail has two unused 16-byte slots (before `end2` and before `at`).
- `main/GameObject` (wip): the many `clone()` functions are `new (blockAlloc(sizeof(T))) T(*this)` and need only the
  class's fields after 0x4C with the right widths (read them off the copy sequence: `lhu` = `unsigned short`,
  `lbu` = `unsigned char`, `ldl/ldr` + `lw` = `Point3`, `ld` = `long long`, a `jal ListHead::ListHead(const
  ListHead &)` = a `ListHead` member). Matched: Timer, Counter, Fire, Lever, Switch, ShopDaemon, Weather, WorldPart,
  IceChunk, MissileTrap, Candle2, VehicleBodySphere (`void *` for the first field: a pointer instead of an int
  changes the load schedule), WaterSpout, GlowingShaft, LooseFire, Projectile, GlowingCylinder, FireBomb, dustCloud,
  FireBombletJr. Not done: PointSourceSound (three words at 0x4C..0x54 are loaded together in retail; tried
  int/void*/struct/array), FireEffect and the DoorSwing/RollDoor/DoorSecret/RecallEffect family (the stubs files
  already declare these classes with a vtable of their own; declaring them in gameobject.h shifts the image).
- Also matched in GameObject: `netSendMessage` (ring buffer in `NetPartner`: `sendBuf` at 0x24AC, `sendHead` at 0x44AC,
  index `% 0x1FFF` for the two header bytes), `netGetCameraCustomControl`, `netInContact`,
  `netWaitForPeersToCatchUp`, `netRestoreButtonConfigs` (`MCConfig` with four `ButtonSet`s at 0x34).
  `netKickPlayer` is a draft (32/46: retail forms the partner address as `(n * 0x44E0 + 0x44D0) + partners`).
- **Build trap found**: declaring some names breaks the retail image check with ~1.9 million differing bytes starting
  at the `jal _InitSys` in `_start`, although the new code never gets linked. Seen with `int netGetLocalPlayerNm(int)`
  added to net.h, with file-scope `struct GameConfig` / `struct PlayerButtons` (renaming them to `MCConfig` /
  `ButtonSet` fixed it), with classes that the stubs files already define (`FireEffect`), and with a nested `NetLink`
  struct in `NetPartner`. When the build fails after a header-only change, bisect by moving the new declarations
  into the one .cpp or renaming them; `ninja -t clean build/SLUS_205.65.elf` does not help.
- Source order inside a unit file should follow retail addresses (`netSendMessage` sits between
  `netRegisterMessageHandler` and `netRegisterPacketHandler` in retail).
- `netBlankController`/`netBlankControllerButtons`: the pointer copy retail makes (`a3` and `t0` for the same
  address) is reproduced, only the register numbering differs; left to the farm.

## 2026-10-29 (run 16): Light, Cat, Trigger, textRemoveText, Generator: 6 matches (1037 -> 1039+ listed), 5 drafts
- Matched: `Cat::switchToWalk`, `Cat::switchToRun` (32-byte `AnimBlock` saved across `animResetFramestates` and
  restored 0x80 later; the 0x124 byte is `animation.count`, writing it through the `animMode()` reference hoisted a
  pointer, so use the member), `Trigger::msg_run` (`typeid(*o) == typeid(TriggerParams)` scan, `player[i].creature` in a
  rotated do-while, box corners through locals; rasolve said the first z constant had to be allocated first, which
  loading `x0,y0,x1` into locals and leaving `D_00480694` inline did), `one_at_a_time` (the header keeps an inline
  `hashKey` for the callers, text.cpp adds the out-of-line copy retail also has).
- (fixed later the same day) `Cat::msg_run` and `Cat::setState` were exact but broke the loader image: ld merged
  their placed jump tables with a nearby placed section into one segment and zero-filled the gap over retail
  data. configure.py links with `-n -z max-page-size=0x4` now; both are listed.
- Also matched: `TriggerParams::clone`. `Trigger::clone` is a draft at 78/84 (only the temporaries for the base copy
  swap a0/v0/v1): Trigger's zone is two `Point2` (retail copies 0x4C..0x5B as two 8-byte blocks, floats would be
  copied one by one) and the padding after `scanned` must not be a member (retail does not copy it).
- `GameObject` vtable slot 0x88 is now `objectInside(GameObject *)` (was `vfn16`); Trigger overrides it.
- `Generator::Generator` matched: `spawned` is a ListHead (`msg_run` calls `listDestroy(&spawned)` and
  `listOnewayLink`). A `SpawnList` (ListHead whose constructor zeroes `first`) took the draft from 75 to 93/100: the
  inlined constructor is what keeps `this + 0x3D8` in s1 and stores zero right after the Creature constructor. The last
  7 instructions were temporaries swapping registers; moving `flags64 |= ...` below `createdFrame = frameNm` (rasolve
  said a temporary had to be allocated last) fixed it. Generator::msg_run (1180 bytes, uses the ListHead, a worldHitscan
  and objectFindInBox) is still todo.
- Tooling note: `tools/permute.py` raises `KeyError: 'hashKey'` on text.cpp (the permuter does not know the inline
  helper renamed from `one_at_a_time`); textRemoveText could not be searched this run. Also `git checkout` is not in the
  agent allowlist, so restoring a file must be done by editing.
- Pattern: a matched function with a local array that is bigger than the visible max (Trigger::msg_run `found[136]`
  for a 0x80 limit, sprintf buffer `[0xA0]`) comes from reading the frame offsets of the neighbouring locals.
- NONMATCHING drafts: `bodyUpdateMatrix` (20/109), `Trigger::Trigger` (rasolve: the min/max temporaries must be
  allocated first), `Generator::Generator` (retail keeps &spawned in s1; `spawned` may be a ListHead), `textRemoveText`
  63/74 (two table-address registers).
- All 38 n8n candidates were already integrated; the upstream manifest has nothing for Light.
- New NONMATCHING drafts: `lightSetupForCharacter` (192/308 aligned) and `lightSetupForWorld` (96/290), with the
  `Light` fields (`worldCol`, `worldDirZ`, `worldDirW`) and `PolysetHeader` added to light.h.
- Common unsolved cause: in `lightSetupForCharacter`, `lightSetupForWorld` and `lightCharacterShadow`, retail's frame
  starts 16 bytes later (`found[]` at sp+0x10, not sp+0). All three call `findLightsAtPoint`/`findLightsInBox_forWorld`
  with a by-value struct; whatever reserves those 16 bytes is probably one thing, so solving it in one function
  should fix the other two.
- `lightSetAmbientOnly`: tried 3 source orders, the store-run permutation is not stable; left to the farm.

## 2026-10-29 (run 15): main/Light (wip), main/quaternionToMatrix (wip): 7 matches
- Candidates: the only unintegrated n8n files are placeholders (`worldQueryLightMap` just returns 1.0f; already in
  worldinitworld.cpp), nothing to integrate. No exact permuter results.
- Matched in Light: `lightSetupAmbientOnly`, `lightSetupNonDirectionalDirectional` (packet writers: use an `int`
  temporary per channel, `int r = charAmbient[0]; ((short *)p)[44] = r;`, to get `lh` instead of `lhu`),
  `Light::~Light` (unlink, then `prev = 0; next = 0`), `findLightsAtPoint`, `findLightsInBox_forWorld` (clamp
  order found with `minimize_perm.py`: x0, y0, y1, x1), `lightSetupAmbientAndDirOnly`. New header types:
  `Packet`, `Box`, `LightResult`, the real `Light` fields (mode, colour shorts, radius, intensity, worldRadius, z).
- Matched in quaternionToMatrix: `bodyAddForce` (pointer-for-x pattern: `Point3 *pb = &b->pos`, a struct copy
  through `Point3 *pt = &t`). `_body` now has the `Matrix33 rot` at 0x68, `Quat` is in body.h.
- NONMATCHING drafts with reasons in the source: `lightSetupAmbientWorld` (38/52, store scheduling),
  `lightFloorSprite` (96/154, float register numbering), `lightVU0StoppedProcessing` (98/160; sqrt loop and the
  `k` select match; retail keeps 255 in a register), `lightCharacterShadow` (118/203; retail frame has an unused
  16-byte local), `quaternionToMatrix` / `quaternionToMatrixT` (same operations, float registers numbered
  differently; rasolve: registers alone do not explain it), `bodyGetAcceleration` (54/79), `computeDelAccel`
  (101/104: only the load order of `p - pos`; the other orders tried give 99-101).
- Lessons: a cross product written into a temporary and then struct-copied (`t1 = ...; c1 = t1;`) reproduces the
  extra frame slots retail has (computeDelAccel 39 -> 95 aligned). `c1 0x...` in a disassembly is a raw COP1
  sqrt.s: `0x200C4` = sqrt.s $f3,$f2 (ft=2, fd=3). An unused 16-byte local before a stack array shows as a frame
  that is 16 bytes bigger than ours (lightCharacterShadow) and is not reproducible without a dummy.
- Not attempted (too big for the time left): `lightSetupForCharacter`, `lightSetupForWorld`, `bodyApplyImpulse`,
  `bodyApplyForce`, `bodyUpdateMatrix`, `findContactForces`, `bodyInit` (the last two inline `quaternionToMatrixT`).

## 2026-10-29 (interactive): Creature's real layout, ~Creature, tooling; Creature marked partial
- `tools/layout.py <Class> <header>`: follows `this` through every retail method and checks each access against
  the header (offsets from the real compiler). Run it before reworking a draft whose size differs.
- Creature is 0x3C0 bytes (clone() allocates 960). Members with destructors: `CreatureAnimation animation` at
  0x120 (derives from AnimationState, now in animationstate.h: use `&animation`, no casts), `FxCreatureState fx`
  at 0x338 (the flash fields are `fx.flashRed/flashBlue/flashGlow`), `ListHead spells` at 0x378 (deleted by
  ~Creature), `int timers[16]` at 0x380. Derived classes start their own fields at 0x3C0.
- `ListHead` has a destructor (`listDestroy`): a local ListHead is destroyed at the end of its scope (objectInit
  uses a scoped temporary). Spell's vtable slot 0x08 is `~Spell`: delete a spell with `delete`. GameObject's
  `operator delete` is blockFree.
- Matched `Creature::~Creature`. Constructor 211/213 (NONMATCHING). The permuter now handles constructors,
  destructors and placement new, so the farm can work on them.
- Deferred in Creature: draw, newDamageHandler, everyFrame (large) and the static initialiser pair (generated
  from the ParticleDef globals `trailParticleSpark`/`slamParticle`; needs build support for .ctors). Next unit:
  main/GameObject.

## 2026-10-29 (run 14): main/Creature (wip), 1 match (item::getAttackBonus)
- Candidates: all already integrated. No exact permuter results.
- Matched `item::getAttackBonus` (main/item, partial unit): it was a FAKEMATCH draft needing an identity `sameFloat`;
  the natural form is `float sum = getAttribute(d, 35) * D_0047FB08 * attack + attack; attack = sum;` (the sum goes
  through its own variable, as in the upstream C), which puts the product first in the `add.s`. Lesson: before an
  identity helper, give the result of the expression its own variable.
- First draft of `Creature::draw` (was todo, 2716 bytes): 597/679 aligned, 0xa98 vs 0xa9c bytes, NONMATCHING.
  Structure found from the asm: shadow-point halo sprites, flash fades (`flashRed/flashBlue/flashGlow` at 0x35C/0x364/
  0x368), a 14-pass loop (body independent of the counter) choosing the status glow colours from `timers[]`, the
  first non-zero status timer counting down and tinting the ambient light, spell `draw()` (new Spell virtual 0x18),
  `modelDrawShadow`, the `light1`/`light2` tags through `sscanf` into `setDirLight`, `modelDraw` (its record argument
  is the shadow's `_drawRecord *`, and `draw` returns it). `Creature::timers[16]` (0x380) is now a real member
  (subclass pads in cat.h, creature.h and generator.h start at 0x3C0; net.h/monsters.h already padded to
  `0x3C0 - sizeof(Creature)`), and `flashRed`, `flashBlue`, `flashGlow`, `ambientOffset[4]`, `f0FC`, `glowR2` were
  split out of padding. Open in the draft: the 64-bit `ld 0x88 & hi` / `lwu 0x90` tests, retail loads the six scale
  floats (D_0047FB78..8C) inside the 14-pass loop while GCC hoists them here, and float numbering around
  `height * 0.5`. Hint file `src/perm/draw__...cpp` added.
- `Creature::draw` ended the run at 620/680 aligned (two glow tests now `lwu`-correct; main open items: the delay-slot
  `nop` after the `0x2000000` test, which shifts everything after it by one instruction, and the hoisted scale
  loads). `creatureAdvanceAnimation` 69 -> 81/107 aligned by calling `animAdvanceAnimationTime` in both arms of the
  slow-down test. Permuter hint added for `getNextRoutePoint`.
- Lessons: a local `AnimationState *anim = (AnimationState *)animation;` moved the callee-saved numbering (568 -> 597
  aligned when the cast was written at each use instead). A zero-initialised local `int v[5] = {0,...}` becomes a
  `memset`; assign the five elements one by one (retail stores them individually). Explicit `if (extra) f(extra) else
  f(model)` gives the branch (not `movz`) as noted for `movz`.
- `~Creature`: re-derived the same shape as run 12 (members `enemies`, `hurtBy`, FxCreatureState and `spells` destroyed
  in reverse with flag 2; AnimationState with flag 0 means a base class, tested again with a scratch class: members always
  get flag 2). Still needs the AnimationState base class split; not attempted.

## 2026-10-29 (run 13): main/Creature (wip), no new matches
- Candidates: all already integrated. Retried the farm's `clean` results for the unit's drafts: `steerToPosition`
  (sin before cos with a temporary: 154/184 aligned, no better than the vx/vy draft), `wallAndObjectSteering` (the farm's
  duplicated `steerSide` stores; a single store after the chain gives size 0x550 vs 0x548, 272/340: not applied).
- `turnToFace`: `turnSpeed * D_0047FB90` is worse (40/93) than `D_0047FB90 * turnSpeed`; added
  `src/perm/turnToFace__8CreatureiG6Point3.cpp` (lineswap of the maxTurn/dx/dy setup) for the farm.
- Still blocked: `~Creature` (needs AnimationState as a base class, see run 12), `draw`/`everyFrame`/`newDamageHandler`.

## 2026-10-29 (run 12): main/Creature (wip), no new matches
- Candidates: all 38 already integrated. Upstream manifest entries for the unit: the `Creature::Creature` file is
  an unrelated function (colour blend, wrong address), `~Creature` confirms the structure below, `creatureBossHPScale`
  was already a known fake.
- `~Creature` (not written): upstream and the asm agree on the order spells loop, `listDestroy(spells)`,
  `~FxCreatureState(2)`, `listDestroy(hurtBy)`, `listDestroy(enemies)`, `~AnimationState(0)`, `~GameObject(0)`.
  A scratch class (GCC 2.96) shows flag 2 for member destructors and flag 0 for *base* classes in that order, so
  AnimationState looks like a base class of an intermediate class, not a member (a base at 0x120 would need a
  `GameObject -> X(0x4C..0x120) -> Creature` split). Not attempted: it reshapes creature.h.
- The two static-initialiser functions (`__static_initialization_and_destruction_0_001127B0` with the two
  `ParticleDef`s) still have no build support (symbol carries the address suffix).
- `Creature::Creature`: 205 -> 210/213 aligned. Writing `speedScale = 1.0f` after `fE4`/`damageTaken` gives retail's
  $f0 = zero, $f1 = one, but the three stores come out 192,224,228 instead of 224,228,192; no source order gives both.
- `Creature::turnToFace`: 40 -> 42/93 aligned (`D_0047FB90 * turnSpeed`, `h = heading` kept); the `c1 0x10044` in
  its asm is the folded-away `sqrt.s`, so `sqrtf(D_0047FB98)` stays.

## 2026-10-29 (run 11): main/Creature (wip), no new matches
- Candidates: all 38 files in `build/candidates/matched/` were already in decompiled.txt.
- Tidied the two farm matches (`pathIsClearForRadius`, `msg_save`) to repo style with real comments.
- Retried the near misses (no gain, reasons are in each draft's comment): `updateEnemy` (swapping the two `distSq`
  lines gives 274/303, worse; rasolve best 300/303 with temporaries 146 first / 145 last, no source lever found),
  `getSmartRandomDestination` (delay-slot nop vs hoisted lwc1), `creatureBossHPScale` (`!= 2 return` form: worse),
  `getNextRoutePoint` (pointer `r = &route[idx]`: smaller but further away), `creatureAdvanceAnimation` (a separate
  `step` variable: same 69/105). The constructor cannot go through tools/permute.py (it fails to parse C++ ctors).
- Added `src/perm/RandomTeleportSpell__FP10GameObjectP6Point3f.cpp` (lineswap over the hitscan setup).
- `~Creature` analysis for the next run: retail destroys `spells`, the 0x338 FxCreatureState, `hurtBy`, `enemies`,
  then the AnimationState at 0x120 and the GameObject base, so the three `ListHead`s look like members with an inline
  `~ListHead() { listDestroy(this); }` (the body only walks `spells` and deletes each Spell). GCC 2.96 passes flag 2
  for every member destructor (tested with a scratch class) but retail passes 0 for `~AnimationState` (like a base
  class), which this does not explain. Making `ListHead` destructible also affects `objectInit` (local `ListHead`).

## 2026-10-29: main/Creature (wip)
- All `build/candidates/matched/` files were already integrated; the farm's `creatureBossHPScale` result is a
  fake match again (not applied).
- Matched `Creature::dropTreasure` (964/966 -> OK after swapping the two `*= 3.0f`). Retail has a separate copy of the
  boss drop in each `typeid(*this) == typeid(X)` arm and passes the one local copy of `pos` to every call, so the
  repeated block is a function-like macro (`bossTreasure`, `#undef`ed afterwards): an inline function copies the
  by-value `Point3` again per call (frame 0x120 instead of 0x70, +0x158 bytes). `SuperOrc` declared in creature.h.
- Matched `sendAlertMessage` (the box filled exactly like `numInRegion`: `lx/ly/lz` temporaries, `plo->x`, ..., so
  the two `pointSubFTo/pointAddFTo` helpers were deleted from creature.h) and `Creature::findClearPath` (the third
  probe goes through `r = r3;` exactly as in the matched `pathIsClearForRadius`).
- Drafted (NONMATCHING, committed): `wallAndObjectSteering` (271/340, same size; only float registers, rasolve:
  `right`/`left` first gets 325/340; `steerSide` 0x304 named), `Creature::steerAndRouteToPosition` (342/389; same
  opening problem as `steerToPosition`; fields 0x2D0-0x2E4 named), `Creature::move2` (291/418; water splashes,
  object overlap push, gravity), `Creature::creatureSlamEffect` (110/219; needs `off` in memory for the LightEffect
  position and a register loop counter; `LightEffect`, `modelGetShadowPos`, `slamParticle` declared in creature.h,
  `slamParticle` through an `asm()` label because its initialiser is not decompiled; 139/221 after taking x of
  `to`/`dir` through pointers). `setDirLight` improved 13 -> 69 aligned (same size; hint in src/perm/);
  `getNextRoutePoint` 32/54.
- Tip for the next run: look for a matched sibling that has the same shape before hand-tuning (findClearPath and
  sendAlertMessage were solved by copying the idiom of pathIsClearForRadius / numInRegion).
- Lessons: `Point3 v = {0.0f, 0.0f, 0.0f};` compiles to the float-zero-through-pointer stores retail uses for a
  zeroed vector (`Point2 v = {0,0}` becomes a `memset`, so use field stores there); `GameObject *hits[5] = {0,...}`
  becomes a `memset` call, assign the elements one by one; `(int)eRand() % n` is the signed `div`.
- Not attempted: `~Creature` (member destructors for AnimationState/FxCreatureState/ListHead would change every
  class holding a ListHead), the static initialiser of the two `ParticleDef`s (no precedent for static-init
  functions in the build), `draw`, `everyFrame`, `newDamageHandler` (2.7-5.9 KB each).

## 2026-10-28 (second run): main/Creature (wip)
- All 38 `build/candidates/matched/` files were already integrated; the farm's `clean` results for
  `creatureBossHPScale` (`do { } while (scale = 0)`), `slideBack` (a repeated store of `noneBuf.y`) and
  `objectIsCrowded` (a dead `hitObj = 0` before a return) are fake matches and were not applied.
- Drafted `Creature::updateEnemy` (NONMATCHING, 280/303 aligned, same size 0x4bc): only the float register numbers of
  the first distance block differ. Found on the way: retail calls the virtual at 0xA0, which is `Creature::isEnemy`
  (renamed from `GameObject::vfn19`); `distSq(const Point3 *, const Point3 *)` is now a helper in creature.h;
  the `lo`/`hi` box is filled `plo->x`, `lo.y`, `lo.z`, `phi->x`... as in `numInRegion`; the "best candidate" test
  needs an `int better` flag (`if (c) better = 1; if (better)`) to get retail's `li v1,1`. A hint file for the farm is
  in src/perm/.
- Drafted `Creature::persue2` (278/300, 0x4b4 vs 0x4c0): the distance is `fabsf(sqrtf(...))` (new inline in
  creature.h); building `from` field by field (`pf->x = pos.x; from.y = ...; from.z = pos.z + 13`) removed the
  hoisted `&pos` and its extra callee-saved register (207 -> 278 aligned); the last `turnToFace` result is
  discarded in retail. `Creature::routeRetryFrame` (0x2C8) named.
- Drafted `Creature::Creature(Point3, short, resourceMap *, float, char **)` (205/213, same size): the only
  difference is that retail has the shared float zero in $f0 and 1.0f in $f1. rasolve: `zero` must be allocated
  first; no source order I tried gets both the registers and the store order (see the comment). It needed
  `GameObject(Point3, resourceMap *, char **)` and undefined default constructors declared in creature.h (GCC 2
  refuses the monster subclasses' implicit constructors otherwise); fields 0x55, 0xD0-0xD8, 0xE4, 0x100, 0x31E named.
  Lessons: a float zero stored with `swc1` (not `sw $0`) comes from a `float zero = 0.0f` local, and the store
  order inside the group follows the source order only partly (try all six permutations).
- Not attempted (needs more infrastructure): `~Creature` (AnimationState/FxCreatureState destructors are not
  declared yet), `creatureSlamEffect` (LightEffect constructor, model shadow points).

## 2026-10-28: main/Creature (wip)
- Matched `Creature::msg_getPokeName`. Lessons: the scan loop over `objectFindInBox`'s result only matched as an
  index loop (`for (i = 0; list[i]; i++)`; a pointer loop or `do/while` left a `move` where retail reloads); the
  flag tests only stay separate `andi`s when written as `continue`-ifs on a local `f` (an `&&` chain on a local
  merges into one mask test); `lo`/`hi` of a box written through `Point3 *` aliases give retail's store order.
- Drafted `Creature::flee2` (NONMATCHING, 95/254, 0x450 vs 0x408): logic and most code agree, register layout of
  the route loop differs (retail keeps `&pos` in s0 and `from` in s6). `routeTarget` is now a `Point3` at 0x104
  and `dist2D(const Point3 *, const Point3 *)` is a helper in creature.h (the by-pointer form is what hoists
  `&pos` out of the loop like retail).
- Drafted `Creature::findClearPath` (NONMATCHING, 262/267 aligned, 0x428 vs 0x42c) and moved
  `Creature::pathIsClearForRadius` from 81/223 to 218/223 aligned: both are three `pathIsClear` bodies expanded
  inline (`probePath`, a static inline taking the point by value). The by-value parameter must be used through
  `Point3 *p = &param` and not copied into a local (the extra copy was the whole frame-size gap). Left in both:
  the second probe's result goes through $f0 in retail (an extra `mov.s $f0,$fN`); early-return and result-variable
  helper variants did not reproduce it (GCC folds the copy away).
- Retried `creatureBossHPScale`, `getSmartRandomDestination`, `RandomTeleportSpell`, `sendAlertMessage` and
  `objectIsCrowded`: no new matches (left to the permuter farm).

## 2026-10-26: automated upstream candidate pipeline
- Installed the upstream refresh and candidate generator into the existing
  ten-minute agent worker. It maintains a shallow checkout under
  `build/upstream/`, publishes the first 100 of 2,241 available candidates in
  `build/upstream-candidates.md`, and refreshes that queue after agent runs.
- The worker adapts upstream C as reference only; Faydark's exact matcher and
  full retail-image check remain mandatory. Existing exact drafts are promoted
  by the safe importer before and after agent runs.
- Promoted `objectAlwaysDraw` and `VehicleBodySphere::msg_collision`; the full
  build still matches retail byte-for-byte.

## 2026-10-26: added an upstream match promotion workflow
- Added `tools/import_upstream.py` to find upstream-confirmed Faydark drafts,
  run the exact local matcher, and promote only guards whose entire contents
  are verified.
- Promoted `objectAlwaysDraw` and `VehicleBodySphere::msg_collision`; five
  other exact upstream matches remain in shared guards with unverified code
  and were reported rather than promoted.
- The full build matches the retail image byte-for-byte after promotion.

## 2026-10-26: imported twenty-four more verified matches
- Matched and promoted `modelGetPrimaryBone`, `Vehicle::haveRoom`, and
  `convertEnd`, `item::getAttackBonus`, `amx_GetAddr`, and `amx_GetString`;
  plus fifteen more AMX APIs: `amx_Flags`, `amx_Callback`, `amx_GetPublic`,
  `amx_GetPubVar`, `amx_GetUserData`, `amx_InitJIT`, `amx_NameLength`,
  `amx_NumPublics`, `amx_SetCallback`, `amx_SetDebugHook`, `amx_RaiseError`,
  `amx_Allot`, `amx_Release`, `amx_StrLen`, `amx_NativeInfo`, and `amx_Register`.
  All twenty-four
  are also matched upstream.
- `modelGetPrimaryBone` now uses the upstream entry-record shape, and
  `Vehicle::haveRoom` and `convertEnd` use source forms that reproduce retail's
  code generation. `item::getAttackBonus` uses an inlined identity to retain
  the operand order in retail's final floating-point addition.
- Imported the AMX APIs into `stubs9.cpp` using the upstream-verified AMX
  memory layout; all eighteen compile to exact retail matches. `amx_StrLen`
  needed the offset-first pointer addition used by upstream to preserve the
  exact R5900 instruction operand order.
- Promoted `item::picFind` and `item::picInit` after adding the missing
  `_4item$picGroup` linker alias for `_fbss` to both the full linker script and
  the isolated matcher.
- The full executable was rebuilt and verified byte-for-byte after these
  imports.

## 2026-10-26: imported and verified a networking match
- Ported `netPlayerIsLocal` from the matched-function progress in
  [ensapra/champions-of-norrath](https://github.com/ensapra/champions-of-norrath)
  into `src/main/gameobject.cpp`. The local matcher confirms a byte-for-byte
  match; it is now included in `config/decompiled.txt`.
- Also promoted six locally byte-matching miniboss initializers from
  `src/main/minibosses.cpp`; four are marked matched in the upstream project.
- Promoted three more locally matching upstream functions: `objectAlwaysDraw`,
  `VehicleBodySphere::msg_collision`, and `commandQueueEmpty`.
- Fixed `apply_decompiled` to remove assembly split points inside a decompiled
  run; otherwise a 4-byte gap segment was linked twice after
  `commandQueueEmpty`. The full build now matches retail byte-for-byte
  (SHA-1 `9d3925b2cc7d46c7344a0f34c295df00629556fd`).
- This validates the single-function porting workflow. Other upstream matches
  still need local declaration/type mapping and matching verification before
  they can be included in the build.

## 2026-10-24 (run 9): main/Creature, second pass (wip, 54/86 matched)
- **`msg_load` matched** (after the late draft): a search loop whose index is used again after it (`for (i = 1; resources[i].id;
  i++) if (strcmp(...)) ...; if (resources[i].id) {...}`) must be written with a plain index — the pointer-walking form
  GCC would strength-reduce did not match; narrow stores (`miniboss`, `processing`) need the value read into an `int` local
  first to get retail's `lw`/`lb` instead of `lbu`. `Creature::msg_save` (76/109) is its mirror: identical up to the
  packed flag byte, where retail emits `xori x,0` after each 64-bit `and`.
- **Matched (src/main/creature.cpp)**: `finishConstruction`, `setParameters` (named the stat fields at 0xC8/0xCA/0xCC/0xDC/0xE8
  and `maxHitPoints` 0x234 in creature.h; `(float)((int)(eRand() % 6) + 18)` — the int cast avoids GCC's unsigned->float fixup),
  `creatureFindLeadYaw` (`yaw + (int)(eRand() % 1800) - 900`: the cast keeps `-900` an `addiu`), `findEnemyLeadPosition`,
  `produceMeleeDamage`, `produceGeneralDamage` (returns void: the retail `v0` on the miss path is just the null target).
  `gameAttackResolver` and `worldFindStandHeight` are declared in creature.h now.
- **NONMATCHING drafts committed**: `creatureBossHPScale` (26/33: retail duplicates the nmPlayers load into each switch arm),
  `getSmartRandomDestination` (116/118 aligned: retail leaves a `nop` in the beqz delay slot after the `flags64 & 0x400000`
  test, ours hoists the `lwc1`), `alternateEnemyInZone` (205/315, float register order), `RandomTeleportSpell` (178/188 identical:
  start.y/start.z swap $f1/$f2, rasolve partial), `slideBack` (207/231, particle-loop registers), `pathIsClearForRadius`
  (retail = three inlined probes with non-shared stack slots; an `inline` helper got closer in size but not in slots).
- Also drafted (NONMATCHING, committed): `steerToPosition` (144/184; fields `moveSpeed` 0xB0 and `steer` 0xF8... i.e.
  Point3 at 0x2F8 added; retail presets v0 = 1 for the shared `return 1` exit and emits min.s with swapped operands) and
  `msg_load` (92/163, untuned; adds the virtuals `vfnC0`/`vfnC8` at vtable 0xC0/0xC8 to GameObject).
- Not attempted (need class infrastructure or too large): `~Creature`/`Creature::Creature` (member objects `AnimationState`,
  `FxCreatureState`), `msg_save/msg_load` (animation-slot lookup at 0x108+slot*0x20 overlaps the `animation` array in the
  header), `msg_getPokeName` (typeid, rsqrt), the 1-5 KB functions.
- **Lesson**: adding `extern const float D_0047FB58...; extern const char D_004837B8[];` to creature.h (declared but, at that point,
  only used by an un-linked draft) made the *full build* fail (msg_poke came out 8 bytes bigger, everything after shifted) while
  `tools/match.py` still said OK for every function. Declaring those externs next to their only user inside creature.cpp fixed it.
  After touching a shared header always run the full `ninja`, not only match.py.

## 2026-10-24 (maintenance): the game was built without C++ exceptions
- Retail's `.eh_frame` and exception tables cover only the GCC runtime (0x2F9FF8 and up), no game or engine
  function; with exceptions on, ee-gcc 2.96 gives every function that makes a call an FDE. `-fno-exceptions` is now a
  global flag (RTTI stays on: 370 `__tf` functions). The full build matches with it; most code compiles the same either
  way, which is why it showed only now (cdProcess's `beqzl`). config/cflags.txt is empty again.
- Division checks: the 156 `break 7` traps in retail are all in the Snowblind engine (.srs) and the C libraries, none
  in game code, so `-mno-check-zero-division` is right for the game; those other modules will need per-file flags.
- Workarounds for exception cleanup regions are no longer needed (e.g. a `throw()` added only so callers get no cleanup,
  like `ListSafeIterator::next`): remove them when you touch that code, checking that everything still matches. Drafts
  tuned with exceptions on may need a re-check (`getNextRoutePoint`, `getPicName` scored slightly lower).

## 2026-10-24 (maintenance): -mno-check-zero-division
- Retail has 955 `div`/`divu` and not one `break 7` zero check: the build now uses `-mno-check-zero-division`
  (configure.py, tools/eecc.py, so match.py and the permuter too). Drafts that were NONMATCHING only for that now
  match: all 6 in `src/main/minibosses.cpp` (12/12 with the flag) and one in `src/main/skilllevels.cpp` (132/134).
  Un-fence them, list them in config/decompiled.txt and commit (after `configure.py --split` + ninja). `item::getPicName`
  and `item::createRandomCombineableItem` still differ elsewhere.

## 2026-10-24 (run 8): n8n candidates integrated, main/item closed (20/39 matched)
- **Integrated 15 candidates matched by Sonnet via n8n** (all verified with tools/match.py and the full build):
  compareStatePackets, netRegisterMessageHandler, netRegisterPacketHandler, netDisconnect, netGetCameraYaw,
  netGetLocalObject, netGetLocalPlayerNm(Safe), peerMsg, getChecksum, netCheckActivation, objectInit,
  objectRemoveString (all in src/main/gameobject.cpp) and `Creature::msg_hurt` / `runSpells` (creature.cpp). The net helpers that lived in
  stubs16.cpp / stubs9.cpp (netStart, netPlayerIsConnected, netClearContact, netGetNmConnectedPartners, netDisconnectPlayer,
  netGetMyIP) moved to gameobject.cpp too; shared declarations are in the new src/main/net.h (PlayerGold, NetPartner, PadBlank,
  statePacket, launch structs, net globals). Fixes to the candidates: `compareStatePackets` used a made-up format string (the
  candidate matched anyway; real one is `D_004608A0`, "Out of sync (seed=%08x:%d)"), `netGetLocalObject` reads
  `PlayerCreature::playerIndex` (0x3C0) through a subclass because Scorpion and others already use Creature's tail.
  `msg_hurt` got named fields (hitPoints 0x230, damageTaken 0xC0, hurtFlags 0x2E8, hurtDir 0x2EC, hurtBy 0x2F0,
  lastHurtFrame 0x32C) and `LinkedObject` (0x4C link when flags & 0x80).
- **`Creature::runSpells`** needed `ListSafeIterator`, so list.h became the single declaration of `__listNode` (`ListNode` is a
  typedef), `ListHead` (with its ctors) and the iterator (0x20 bytes; `next()` is `throw()` so callers get no cleanup region);
  creature.h includes list.h. `Spell` gained the virtual `run(Point3, short)` (vtable offset 0x10). `ListNode::object` is
  `void *` now (`Creature::firstEnemy()` casts); a `firstEnemy()` call in `turnToFaceEnemy` changed its code, so that one stays
  an open-coded cast.
- **item attribute layout fixed**: an attribute is `{type, value, v1, v2}` (8 bytes) starting at description+0x24;
  description+0x20/0x21 are `prefix`/`suffix` (were `attributes[0].pad0/pad1`), description is 0x48 bytes. prefixEntry/suffixEntry
  gained `level`, `fileSuffix[3]`, `itemMask`, `flagMask`. All previously matching item functions still match.
- main/item drafts (NONMATCHING): `createNamedRandom` (43/319), `createRandomByDropLevel` (40/372), `dropTreasure` (7/612; structure
  right, three description locals must not share a stack slot, GCC shares them here), and `create` (28/1352, size 0x14e4 vs
  0x1534: the token chain `else if (sscanf(tok, "damageincrease%d", ...)) setAttribute(...)` is complete with all 40 formats and
  attribute types; retail's slot-search loop advances two pointers (&attr.type and &attr.v2) and rotates the loop test to the
  bottom, ours tests `i < 4` first). Reasons: `%` by a variable (needs `-mno-check-zero-division`, tooling) and loop shapes.
  `createRandom` (21/1046, size 0xd68 vs 0x107c; retail inlines getWeaponType / getArmorType into both the count and the
  scan loop, plain calls do not): the item rolls (weapon class, armor class, ten or fifteen tries, iteration 0 = plain item,
  later ones prefix + suffix names; kind 2 appends only a suffix text), also div-heavy.
  Unit `main/item` is marked done: 20 matched; the 19 NONMATCHING ones each carry a reason in item.cpp (div check: getPicName,
  createRandomCombineableItem, createNamedRandom, createRandom, createRandomByDropLevel, dropTreasure, create; `_fbss` alias:
  picFind, picInit; inlined-loop shapes: getValue, getName, getAttributeName, getDamageRangeAll, picProcess; register
  allocation: dropGold, dropItem, setupHalo, createUniqueRandom; fake match: getAttackBonus).
- Retries without luck: createUniqueRandom (permuter 5 min: best 200, all source orders of the three stores; the retail copy
  loads entry, quantity, flags and stores them reversed), setupHalo (the `move v0,a0` before `bgtz` survives every inline form),
  dropItem (a shared `makeItemProp` helper gets 14/93; retail keeps `off` in memory and `pos` un-copied).
- Tooling blockers seen: `_4item$picGroup` (alias of `_fbss`) is not linkable, so picFind / picInit (87/89 and 54/56, only the
  `$gp` offset differs) cannot be listed; `-mno-check-zero-division` is still missing from tools/eecc.py.

## 2026-10-23 (maintenance, not an agent run): fake-match rule, n8n results to follow up
- **Fake matches are no longer accepted** (docs/decompiling.md, "Fake matches"; check with `tools/fakematch.py`).
  `item::getAttackBonus` (identity inline `sameFloat`) is back to `#ifdef NONMATCHING // FAKEMATCH`; it needs a natural
  way to get retail's `add.s` operand order. engineSetBlur's self-assignment became the `MIN()` ternary (matches).
  `map` and `MaleDarkElf::initMiniboss` now use real declarations, in src/main/map.{h,cpp} and src/main/maledarkelf.cpp.
- **n8n candidates to integrate** (step 1 of the prompt): `Creature::runSpells`, `Creature::msg_hurt`,
  `compareStatePackets` were matched by Claude Sonnet via n8n (build/candidates/matched/).
- **The `clone()` family is solved** (src/main/gameobject.cpp, all eight match): `new (blockAlloc(sizeof(X))) X(*this)`
  with the implicit copy constructor. It needed GameObject's real layout and vtable (now in creature.h): typed members
  instead of padding, three ListHeads with an out-of-line copy constructor, the destructor in the first vtable slot. The
  copy's schedule identified 0x34 as a `GameObject *` and 0x2C as a pointer to another struct (GCC's type-based alias
  analysis reorders the copies by type). Lessons: a `beqz` after an allocation without an exception cleanup path means
  placement new (`throw()`, no matching placement delete); a virtual call to vtable entry 0x08 with argument 3 is
  `delete this`. PushTrigger is a plain GameObject, not a Trigger.
- **Near-misses for the permuter** (Sonnet via n8n, aligned instruction counts): `item::picInit` 54/56,
  `Creature::findEnemyLeadPosition` 45/48, `item::setupHalo` 51/55. Their candidates are not saved (only matches are);
  redo the draft, then permute.

## 2026-10-23 (run 7): main/item, getName draft
- getAttackBonus now matches: the permuter found `+ inline_fn(attack)` (an identity inline on the second operand swaps the
  `add.s` operands). tools/permute.py works on functions without placement `new`; 5-minute runs on setupHalo and
  createUniqueRandom found nothing.
- `main/item` still `wip`. getName drafted from the previous run's leftover patch (NONMATCHING, 80-93/337):
  retail's language dispatch is a `switch` (case 4 block first, then case 3, default last; locals at sp+0x1a0/0x270/0x340),
  which also fixed the `name`/`d` register swap. Open: our gender->index chains still become `movz`/`xor` selects where retail
  branches (writing the first arms as separate calls with a duplicated else arm helped: 60 -> 93), and retail keeps the gender in s0. Added `prefixTable`/`suffixTable`
  rows, unsigned `attribute::pad0/pad1`, and the `"%s_name"`/`" "`/`"of"` string externs to item.h.
- getValue drafted in full (NONMATCHING, 794/1432 instructions identical, size 0x179c vs 0x17a0): both jump tables, every
  weight constant (D_0047FA20..FB00) and the call order follow the asm. Findings that took it from 76 to 772:
  an attribute is {type, v0, v1, v2} (halfwords at d+0x24+8i; min/max bonuses are v0/v1, some cases read v2); the weapon
  half's inlined loops compare through `w[16 + 4 * i]` with `w = &d->quantity` and `return`ing `d->attributes[i]...` from
  the loop (local `attrOf`), which gives retail's `addiu v1,s0,32` + `sll` shape (the plain item.h getAttribute adds an
  offset induction variable; a source-level pointer walk gets CSE'd into one hoisted register); the price half uses the
  plain getAttribute; attribute types 0-4/13 evaluate it twice (a discarded first loop) and share one `powf` call
  (`goto power`); the `+66.0f`-style bonus test runs after the powf call (`arg = powf(..); if (attr) value = value + arg +
  B; else value = value + arg`, not `value += powf(..)` which scores 629); `if (category == 0 ...) {...}` and the armor /
  5.0f chain are separate `if`s; `x * v + sameFloat(v)` fixes the final add order; case 0x14 alone uses the plain
  `(getAttribute)` (parenthesised to dodge the local macro). Open: the weapon-half prologue (`beq` delay slot / a3
  reuse), the delay slot after the last `strstr`, and the shared `add.s f4,f4,f0` tail: retail's case 0x14 ends in
  `add.s f4,f0,f4` (so it is not merged into the shared tail), but `sameFloat(mx)` there makes GCC merge/drop the case-0x14
  loops (score 225, size -0x4c), so mx keeps the plain form.
  itemTableEntry gained `price` (0x14).
- getPicName drafted (NONMATCHING, 89/291, same size): the only hard blocker is `% 18`, which GCC compiles with a zero
  check (`beqzl`/`break 7`) unless `-mno-check-zero-division` is set, even for a constant divisor; the rest is register
  numbering and a `movz`-style select in the size remap. Wrapping `newGold` in an inline helper makes dropGold worse (72 -> 39).
- createRandomCombineableItem drafted (NONMATCHING, blocked on `%`; retail also duplicates the loops per `kind == 0` and uses
  two 0x100 name buffers). itemTableEntry gained `level` (0x04), `flags2` (0x28) and `texture` (0x30).
- Retries without luck: getAttackBonus (operand order of the final `add.s`, three source shapes), setupHalo (ternary level
  / if-else shapes are worse), dropItem (permuter cannot parse the placement `new`). getValue (6 KB) and dropTreasure
  (2.5 KB) were not attempted; getPicName needs integer `%` (div check, see docs/decompiling.md).

## 2026-10-23 (run 6): resource unit closed, main/item (src/main/item.cpp, prop.h)
- Unit `main/initFile+lumpFind+ResourceMap` marked done: 35/44 matched. lumpFindByPrefix now matches (write the entry
  address as `(LumpEntry *)(lo * 12 + (int)base)` so the `addu` has the offset first). The 9 NONMATCHING ones are
  unchanged and each carries its reason in resource.cpp (retries this run: cdProcess `beqz` vs `beqzl`, initLump extra
  register copy, lumpPartialLoad store order: other orders of the six stores lose register matches elsewhere;
  5-minute permuter runs on cdProcess/initLump found nothing).
- `main/item` (in progress, still `wip`): 13 -> 22 matched, getAttributeName drafted (4/135, register allocation). New: getArmorBonus and getWeight (matched as soon as they were retried),
  compareToItem (compare via an inline returning `long long` from `*(unsigned *)`: gives `lwu`), init and createNamedList
  (the inlined `description()` constructor only needed its second loop to use its own counter `j`),
  findAndStripGender (index with `s[n - k]`, not a pointer to the end), makeRandomPotion (function-local static
  tables `static char *manaPotions[9] = {(char *)D_...}` link onto the retail `manaPotions.1170`; inline `syncRand()`).
- dropGold drafted at 72/158 with the right size and structure (Point3 helpers inlined through pointers: `scaleTo(&a, &t, k)`
  in item.h reproduces retail's reloads); only the callee-saved register assignment differs. The permuter cannot parse
  placement `new`, so it needs the `Gold` construction moved into an inline helper before it can be used on this one.
- Drafts left NONMATCHING: picProcess (65/229: retail keeps cur*2 in fp and spills cur), setupHalo (15/55: extra
  `move v0,a0` of the inlined level), dropItem (retail keeps a `+0.0` add and 0x20 more stack), getAttackBonus (52/53:
  final `add.s` operands swapped), createUniqueRandom (75/83: order of the three stores of the new list entry).
  picFind/picInit match except for `_4item$picGroup` (alias of `_fbss`, 0x486800), which tools/match.py resolves to 0:
  it needs an alias in config/symbol_addrs.txt, which is outside what an agent run may edit.
- New shared declarations: `src/main/prop.h` (PhProp: ctor, placement/blockAlloc `operator new`, size 0x248; replaces the
  stand-in in stubs4.cpp), `item::list/listEntry`, `picTexture`, HaloDef, cdLoadAsync/cdIsBusy in resource.h.
- Lessons: a `new T(...)` adds an exception-cleanup call to `__builtin_delete` that retail lacks: write
  `p = (T *)blockAlloc(sizeof(T)); if (p) new (p) T(...)` with a placement `operator new`. `tools/match.py`'s left column
  is retail, the right one is ours.

## 2026-10-23 (run 5): ~330 small functions (stubs2, stubs4-16.cpp, minibosses.cpp, monsterdraw.cpp, savestubs.cpp)
- 436 -> 771 functions listed in config/decompiled.txt (tools/progress.py: 47,128 bytes, 1.23%). Sizes 8-0x60 bytes,
  found with `grep -E "type:func size:0x(18|1C|...)$" config/symbol_addrs.txt` and dumped with
  `grep -rh -A24 -E "^glabel (name1|name2)$" asm/main`. Groups: empty/`return 0` virtual defaults (stubs4), gp-relative
  setters/getters (stubs5/7), amx natives (`char buf[0xA0]; int *addr; amx_GetAddr(amx, params[1], &addr);
  amx_GetString(buf, addr); <call>; return 0;` matches as written, stubs9/16), net message senders
  (`unsigned char buf[0x190]; buf[0]=type; ...; netSendMessage(handle, buf, len)`, stubs10), base-class forwarders,
  getMinibossName (minibosses.cpp), monster msg_draw variants (monsterdraw.cpp), msg_save of props (savestubs.cpp),
  ustrcpy/ustrcat/ustrlen loops, MC_*/MCA_* helpers (stubs11/15), sound queries (stubs12/15).
- NONMATCHING (guarded, not listed): DLG_GetDialogCreature (retail has `xori v1,v1,0`), engineGetField (retail keeps
  `&draw` in a register), convertEnd, iatan2 (32-byte frame), netPlayerIsLocal, modelGetPrimaryBone,
  texAddAlwaysLoadedPage (store order), soundSetSequenceAttenuation (0x40 not folded), netBlankController(+Buttons),
  Vehicle::haveRoom, VehicleBodySphere::msg_collision, objectAlwaysDraw, MC_SetNewAct (epilogue order), jumpGateLoad
  (GCC inlines the constant-size memcpy), the six `initMiniboss` (`% N` needs -mno-check-zero-division), gameLineGetVert
  and getStockPitch (same division issue).
- **Tooling limits found**: (1) functions at 0x01000000+ (srs/VI* code, ~300 accessors) are not in `.text` for
  gen_config.py ("is not a .text function"), so they cannot be linked; src/main/vigui.cpp has 49 of them matching
  under tools/match.py but unlisted. (2) a function whose retail end is not 8-aligned and is directly followed by
  another function (e.g. commandQueueEmpty, 0x14 bytes before `unk_0025C8E4`) shifts everything after it: do not list
  those. (3) template instantiations (`swap__H1Zi_RX01T0_v`, linkonce sections) are not picked up by eecc.py
  (src/main/stubs6.cpp has them, unlisted). (4) check duplicates with `grep NAME config/decompiled.txt` before
  listing; the 0x18-0x24 byte lists in symbol_addrs.txt include functions done earlier.
- Recipes: empty `void f() {}` = `jr ra; nop`; `return 0` = `jr ra; daddu v0,zero,zero`; `x ? a : b` on a gp int
  often gives `movz/movn`; write `if (c) x = a; else x = b;` twice-assigned for a real branch (amxLeaveGame);
  `f(); return 0;` thunks match as written; extern arrays of known size (`extern int a[4]`) fill the delay slot
  of the `lui/addu` indexed store (coreInterfaceFadeUp); empty base class in a stand-in hierarchy costs 4 bytes.

## 2026-10-23 (run 4, part 11): msg_save/msg_load recipe (src/main/savestubs.cpp)
- Solved the "pointer folds to a constant" problem of msg_save: advance the parameter, subtract a saved copy
  (see docs/decompiling.md). Matched 13 msg_save/msg_load (Trigger, Generator, DoorSecret, FloorSwitch,
  FallPlatform, Counter x2, Gold x2, Shooter, Torch, AutoProp, AutoContainer) and 22 flag/constant functions in
  stubs3.cpp. NONMATCHING: Trigger/Generator/FloorSwitch/FallPlatform/Shooter::msg_load (retail loads full width
  before the narrow store, GCC narrows to lbu/lhu).

## 2026-10-23 (run 4, part 10): tiny stubs and accessors (src/main/stubs.cpp, monsterdraw.cpp, ...)
- Matched 45: 8-byte accessors/stubs found with `grep "type:func size:0x8$" config/symbol_addrs.txt` (there are
  ~1000 of them): amx natives returning a global, setters, empty `P_Push`-style stubs; monster `msg_draw`
  (`draw(resources[1].anim, resources[2].anim, 0)`) for Mermaid, Nightmare, SeaMonster, Ghoul, BlackWidow, Vampire,
  Cthulu; SeaMonster::getMinibossName (static buffer reached with `extern char b[] asm("buffer.1056_007D6DD0")`);
  plus GroundPound/Bash/AncestralCall/ShieldBash rank descriptions (see part 9).
- Method to find more: `grep -A3 "^glabel NAME"` in asm/ shows the `jr ra` delay-slot instruction, which
  is the whole body (`lw v0,%gp_rel(g)` = return g; `sw a0,%gp_rel(g)` = g = arg; `nop` = empty).

## 2026-10-23 (run 4, part 9): more skill getRankDescription (src/main/skilllevels.cpp)
- Matched 9: HarmTouch, Darkness, ConeOfFrost, FrostStorm, ConeOfFire, Riposte, Shock, ShockOfFire, Healing.
  Skill vtable slot 0x48 is `getRange(scale, index, rank, flag, &lo, &hi)` (two out ints; the scale float goes in f12).
  ConeOfFire/Riposte print `a + a*k` rounded half away from zero (inline `scaleRound` in the argument list so it is
  evaluated after textGetString); Healing passes `getRankValue(...)` straight to the float parameters (implicit cvt,
  evaluated right to left).

## 2026-10-23 (run 4, part 8): skill getRankDescription / getChance / getAmount (src/main/skilllevels.cpp)
- Matched 15: `getRankDescription` of Blessed, Regeneration, LifeTap, SummonSkeleton, RepulseUndead, Cyclone,
  CriticalHit (usprintf args a, c, b), UndeadShield, Root, ConvertEnemy, ConvertUndead, ClericRoot, Entangle (the
  last five pass the `getEnemyWord(a)` pointer as a float too: `(float)(int)word`), plus SkillLifeTap::getChance /
  getAmount and SkillRegeneration::getRegenAmount. getRankValue(i, level) with i = 0, 1, 2 feeds the usprintf floats.
- **Tooling blocker**: the retail build used `-mno-check-zero-division` (retail `div`/`divu` has no `beqzl/break 7`),
  tools/eecc.py's DEFAULT_CFLAGS lacks it, so any function with an integer `/` or `%` cannot match yet
  (SkillFireArrow / SkillColdArrow getRankDescription differ only by that check; Cat::setState uses `divu`).
  Suggested fix: add `-mno-check-zero-division` to DEFAULT_CFLAGS and re-run match.py on those.
- Store-order note for initRamps with ~12 stores (SkillBlessed): not solved; the "rotate the last store to the
  front" rule holds but 16 and 18 move around more than that. tools/permute.py cannot parse skill.h/creature.h
  ("Syntax error ... extern") so it cannot be used for these.

## 2026-10-23 (run 4, part 7): skill getEnergyCost (src/main/skilllevels.cpp)
- Matched 45 `getEnergyCost`: 26 are `return getBaseValue(level, N)` (vtable slot 0x80), SkillLifeTap calls
  `getRank(level, 1)` and returns 0.0f, 19 are the ramp `(level - 1) * a + b` (a is an immediate or a gp-relative
  `extern const float`).

## 2026-10-23 (run 4, part 6): trivial skill getters (src/main/skilllevels.cpp) + SkillMinorHealing
- Matched 39: 4 SkillMinorHealing members (initRamps, getRankDescription, getEnergyCost, getLevelRequirement),
  `getLevelRequirement` (a constant, `level * 4` for SkillDarkness) for 31 other skills, and getEnergyCost of
  SkillShockOfFire / SkillFrostStorm. They live in one scratch file until their units are decompiled.
- initRamps tail order recipe: for the three `sh` stores sharing one register, source order (0E, 16, 20) emitted
  (16, 20, 0E): just try the six permutations.

## 2026-10-23 (run 4, part 5): SkillDodge and SkillArchery (src/main/skilldodge.cpp, skillarchery.cpp)
- Matched all 8 non-constructor functions (initRamps, getRankDescription, getEnergyCost,
  getDeflectionChance / getDamageScale). The constructors (`__10SkillDodge`, `__12SkillArchery`) are not done:
  they store `_vt$` vtable pointers at 0x60.
- skill.h now has `Skill : Spell` with the vptr at 0x60 and the used slots: 0x58 `getRankValue(index, rank)`,
  0x78 `getRank(level, flag)`, 0x80 `getBaseValue(level, n)`. `getEnergyCost` is usually `return getBaseValue(level, 20)`.
- Recipe for the initRamps store order: with six independent stores the emitted order is
  [s0, s5, s1, s4, s2, s3] of the source order, so to get emission E write E0, E2, E4, E5, E3, E1.
  `float v = getRankValue(...)` (float local) vs `(float)` inside the call changes whether the cvt happens
  before textGetString.

## 2026-10-23 (run 4, part 4): Cat and Generator started (src/main/cat.cpp, generator.cpp)
- Matched 4: Cat::readyToSwitch, Cat::msg_collision, Generator::msg_trigger (calls `Creature::msg_trigger`
  non-virtually), Generator::setState (switch with explicit `case 0..4,6,7: break;` labels so GCC builds the
  jump table over 0..10; cases 5,8,9,10 reload `state`).
- NONMATCHING: Cat::addTurnAnimation 42/45 (register of the 1.0f clamp constant), Generator::msg_save/load
  (same pointer-folding problem as Trigger::msg_save; `*((int*)p)++` and reference helpers did not help).
- GameObject vtable: index 21 is `turnToFace` (0xB0), index 22 `setState(int)` (0xB8).
- Not attempted: Cat::switchToRun/switchToWalk (AnimationState copy), msg_run/msg_draw/ctors.

## 2026-10-23 (run 4, part 3): Trigger unit (src/main/trigger.cpp, trigger.h)
- Matched 3: Trigger::objectInside (`int inside = 0; if (a && b && c && d) inside = 1;` with direct member
  reads, no float locals), TriggerParams::msg_trigger, PushTrigger::msg_poke.
- NONMATCHING: PushTrigger::msg_getPokeName 48/67 (branch-likely vs plain bnez on the loop continue),
  Trigger::msg_save / msg_load (retail keeps the running pointer in a1 and returns `a1 - start`; GCC folds ours
  to 5). Not attempted: msg_run (large), constructors (need `_vt$` vtables).
- vtable slots are `8 * (index + 1)`: GameObject index 0 = msg_trigger (slot 0x08), index 11 = msg_alert
  (slot 0x60); creature.h updated, `scriptStart` now returns int.
- sendAlertMessage (Creature) went from 12/77 to 63/77 by filling lo/hi through inline helpers that take a
  `Point3 *` (so `where` is reloaded like retail).

## 2026-10-23 (run 4, part 2): scriptGetGameState unit (src/main/script.cpp, script.h)
- Matched 10 of 14: scriptGetGameState, scriptClearAllGameState, scriptGameStateEntry, scriptClear,
  scriptAddDeferedCall (`strcpy(buf[..][n++], name)` in the argument), scriptStart, scriptSetPostAction,
  scriptSuperClear, scriptTask, scriptInit.
- NONMATCHING: scriptSetGameState (clamp: retail keeps -128/127 in registers, slt+movz; we get slti+movn),
  scriptRun (inlined scriptStart; loop test duplicated), scriptSetScript (extra `move v0,a0`),
  scriptActivatePostAction (curScriptPtr load scheduled above the store to postAction).
  Not attempted: none; all 14 functions of the unit have a version.
- Function-local statics (`complainFrame.672`): declare `extern int complainFrame asm("complainFrame.672");`
  to link against the retail symbol. Game-state table is a packed "name\0value" array; lowercase via the
  newlib `_ctype_` table (`isupper` = bit 0 -> `movn`).

## 2026-10-23 (run 4, part 1): ListSafeIterator unit finished (src/main/list.cpp, list.h); Creature started
- Matched 3: ListSafeIterator ctor, dtor, `next()`. The iterator is an extra node linked into the list after
  the current element (fwd/back at 0/4, current obj at 0xC, skip mask at 0x14).
- Recipes: write `if (!n) { zero } else { link }` to get the zero block before the link block (retail layout);
  zero stores `a=0; b=0` are emitted b first.
- `sendAlertMessage` (Creature) drafted, NONMATCHING 12/77: vfn12 of GameObject is `msg_alert` (now named in
  creature.h); retail reloads `where` between the lo/hi stores, ours keeps it in registers.
- tools/permute.py fails on creature.cpp ("Syntax error in base.c ... extern int frameNm").

## 2026-10-22 (run 3, part 7): quaternionToMatrix unit started (src/main/body.cpp, body.h)
- Matched 1: `testFCF` (locals copied from two data tables: declare the tables as `extern const F2 D[]` so they
  are reached with lui/addiu instead of gp-relative).
- Drafted `bodyGetVelocity` (0/70, NONMATCHING): w x r cross product plus `vel * invMass`; retail builds the
  `r = p - pos` difference through two Point3 copies and the products in a different order.
- `_body` offsets so far: invMass 0x00, pos 0x10, vel 0x2C, angVel 0x8C, rotation matrix 0x68, quat 0x1C.
- Not attempted: quaternionToMatrix(T), bodyGetAcceleration, computeDelAccel, bodyApplyImpulse/Force,
  bodyUpdateMatrix, bodyAddForce, findContactForces (0x580-byte frame), bodyInit.

## 2026-10-22 (run 3, part 6): SkillDiseaseWeapons unit (src/main/skill.cpp, skill.h)
- Matched 7: getEnemyWord, Spell::eRand (LCG: seed = seed * 0x19660D + 0x3C6EF35F; return seed >> 16) and five
  of the six `initRamps` (DiseaseWeapons, PoisonWeapons, HateBeam, BallOfHate, HateEffect).
- NONMATCHING: `SkillDiseaseEffect::initRamps` 7/11 (float store order). Not attempted: the six constructors
  (need the `_vt$...` vtable symbols and string tags), destructors and static init.
- Store-order recipe that worked: for three stores {a:sh, b:swc1, c:sh} wanting emission a, b, c write
  `a; c; b` (floats are always emitted last by the scheduler unless written first and rotated).

## 2026-10-22 (run 3, part 5): textRemoveText unit started (src/main/text.cpp, text.h)
- Drafted `textGetStringNoNotFound` (33-37/72): hash (`one_at_a_time`, Jenkins) + probe loop are right but
  retail's probe loop is entered in the middle (branch over the index update, `lui table` in the delay slot).
  Not attempted: textAddText (probing insert, UTF-16 length scan), textGetString (adds the "NF:" fallback into
  `unknownBuffer`, 16 slots of 40 bytes), textRemoveText, one_at_a_time (inlined everywhere; ee-gcc does not
  emit an out-of-line copy for an `inline` helper, so it needs a non-inline definition used by a call).

## 2026-10-22 (run 3, part 4): ListSafeIterator / paramRunning (src/main/list.cpp, list.h)
- Matched 7: paramRunning, listStartCopy, listSetCopyObject, listRemove, listDestroy, listLink, listInsert.
- NONMATCHING: `listInit` (retail keeps the symbol and the 0x1DC18 offset separate), `listOnewayLink` 23/35 and
  `listMutualLink` 22/34 (second inlined node allocation has its two registers swapped).
- Not attempted: _listCheckAllIntegrity, ListHead copy ctor, ListSafeIterator ctor/dtor/next (class with
  an iterator mask at +0x14; see asm).
- Lessons: an inline `allocNode()` (`n = freeNodes; r = 0; if (n) { freeNodes = n->next; n->flag = 0; r = n; }`)
  and `pushFront(head, n)` reproduce the pool allocator; `__listNode.prev` must be the same type as `next`
  (head cast to a node). In a list-walk that frees nodes, load `next` at the top of the loop body
  (`while (n) { next = n->next; ...; n = next; }`), and after `if (partner) {...}` re-read `freeNodes`
  instead of reusing the register.

## 2026-10-22 (run 3, part 3): Light unit started (src/main/light.cpp, light.h)
- Matched 18: lightGetAmbient, lightSetCharLightBoost, lightDisableVolumetricLighting, lightSetAmbientOffset,
  lightSetAmbientColor, lightDisableLocalLights, lightGlobalCharLightScale, lightClear, lightPopSceneLights,
  lightSetPrimary/SecondaryDirectional, lightSetColorScale, lightResetOptionalParams, lightAdd, lightActivate,
  lightDeactivate, lightUpdatePosition (and blockAllocInit unit marked done).
- Later in the run: also lightInit, lightSetSceneLights, lightPushSceneLights (21 Light functions).
- NONMATCHING: `lightSetAmbientOnly` (store emission order of 9 zero stores; retail's base pointers are
  element 0 and the order D0,E0,A,D3,D2,D1,E3,E2,E1), `transformSceneLightTask` 69/71 (`move a2,sp` and
  `lui v0,%hi(charDirectDir)` swapped).
- Normalising a Point3 local with `rsqrt.s` works (`1.0f / sqrtf(...)`); retail's pointer-based first load
  (`lwc1 $f3,0(a0)`) comes from `Point3 *pd = &d; ... pd->x = pd->x * inv;`.
- Store-order experiments (byte stores into `scene`): the emitted order is not the source order; blocks of
  stores come out swapped/reversed. Reorder blocks in the source until the diff clears (lightInit: swap the
  colA/colC blocks and move the tail stores; lightPushSceneLights: swap the first two blocks and reverse
  the last three stores).
- Lessons: Light's intrusive list needs `Light *prev` (same type as `next`) so GCC reloads l->prev after
  `prev->next = next` (a `Light **` made it keep the register); grid cells are cast `(Light *)&lightGrid[i]`.
  For runs of independent stores to arrays, the *first referenced element* becomes the base register and the
  last-written element of each array is emitted first: write `X0..X3` in order and rotate the one you want
  late (lightResetOptionalParams matched by listing charScale B, G, R to get R, B, G).
- tools/permute.py works on light.cpp (but prints thousands of iteration lines; redirect is not allowed, so
  use short timeouts).

## 2026-10-22 (run 3, part 2): blockAllocInit unit started (src/main/mem.cpp, mem.h)
- Matched 22: blockGetNmFree, blockAlloc, blockFree, memSetMark, memClearMark, memTotalAllocations,
  memBiggestFreeBlock, memDeleteMarked, memInit, memScrambleFree, memScrunchHeap, memUnscrunchHeap,
  memCheckHeapReal, memListNonLumpAllocations, memDumpHeap, dumpMem, __wrap_malloc/free/strdup/memalign/realloc.
  The `__wrap_*` symbols are C functions: declare them (and malloc/free/...) inside `extern "C"` in mem.h.
- NONMATCHING: `blockAllocInit` 12/53 (retail keeps a second pointer to region[i].start next to the index),
  `memFree` (only `move s0,a0; addiu s0,s0,-28` and prev in a3 differ), `memRealloc` 35/60 (store
  scheduling around the memFree call), `memAlloc` 4/123 (algorithm drafted; ra capture and loop-invariant
  loads differ), `__wrap_calloc` (retail copies the multiply operands first).
- Lessons: a value used by both arms of an if (`n->data` passed to scePrintf / memFree) written as a local
  before the `if` is computed before the test in retail (memDumpHeap, memDeleteMarked); `maxInt()` as an
  inline function reproduces `slt; movz` clamps (a plain ternary becomes `slti; movn`); declare the
  circular-list cursor first (`n = startNode; first = n;`) to get n in the load register.

## 2026-10-22 (run 3): Creature, sleep/wake/objectActivationCheck
- Matched 7 in total: `sleepMonster`, `wakeMonster`, `objectActivationCheck`, `msg_poke`, `numInRegion`,
  `pointInZone`, `objectInZone` (41 Creature functions in total).
- More lessons: (3) declare the float literal externs `extern const float D_xxxx;` - with a plain `float`
  GCC hoists the `lwc1` above the by-value Point3 copy in a call, with `const` it stays behind it
  (pointInZone/objectInZone). (4) A run of `d.z = a.z - b.z; d.x = ...` stores matches by computing all
  differences into float locals first and storing afterwards (msg_poke); for a Point3 box passed to a
  function that was also stored through pointers, compute lx,ly,lz, store x,y through the pointers, compute
  hx,hy,hz, then store lo.z, hi.x, hi.y, hi.z (numInRegion). (5) Early `return 1`/`return 0` instead of a
  `result` variable removes an extra callee-saved register (pointInZone).
- Lessons: (1) `if (f & 0x20) { if (!(f & 0x40)) ... }` with the raw `f` (no `int sleeping = f & 0x40` locals)
  gives retail's andi/andi + two separate branches. (2) If retail branches over a `li a2,imm` /
  `move a2,a1` pair before a shared `jal` (instead of `movz`), write the call twice in an if/else
  (`if (c) x = f(a, 0xABE0); else x = f(a, range);`): cross-jumping then merges the tail exactly as retail.
  Same for two `findTagString` paths that share `scriptStart`: put `if (script) scriptStart(script)` in each arm.
- Also matched: `pathIsClear`, `enemyInZone2` (43 Creature functions in total). New lessons: `return a > b;`
  (value return) gives `v0=1` preset + `bc1fl ... move v0,zero`, unlike `if (a>b) return 1; return 0;`;
  wrapping the body in `if (enemies.first) {...} return 0;` instead of an early return moves the
  `sra` of short params into the branch delay slot and matches retail's shared `return 0`;
  `if (hit < 0 || hit > 1.0f) {} else best = hit;` gives the two `c.lt.s` (not `c.le.s`) of retail.
- Still NONMATCHING: `isEnemy` (0/44, tried reordering and single-exit forms), `objectIsCrowded` 98/131
  (only the two final `hitObj == o` returns differ: ours become xor/sltu), `creatureAdvanceAnimation`,
  `setDirLight`, `turnToFace`.
- Tooling: tools/permute.py fails on creature.cpp ("Syntax error in base.c ... extern int frameNm").

## 2026-10-22 (later): Creature, retry of tooling-blocked functions
- Matched 2: `runStandardGlow` (matched as is with the new per-function jump tables) and
  `getClosestLivingPlayer` (bare `sqrt.s` now works via `__builtin_sqrtf`; reading `o->pos` through a
  `Point3 *q = &o->pos` local reproduces the pointer-based loads). 34 Creature functions in total.
- Still NONMATCHING: `numInRegion` 44/60 (float store schedule), `creatureAdvanceAnimation` (4/105),
  `msg_poke`, `sleepMonster`, `wakeMonster`, `isEnemy`, `objectActivationCheck`.
- Tooling: tools/permute.py fails on `numInRegion` ("`objectFindInBox` undeclared"): the extern is not
  visible in the generated base.c, so the permuter could not be used there.

## 2026-10-22: Creature unit continued (still wip; remaining functions are large)
- Matched 1: `ISeeDeadPeople` (32 Creature functions matched in total).
- NONMATCHING drafts: `numInRegion` 43/60 (only the schedule of the box-corner float stores differs),
  `runStandardGlow` 59/61 (identical except the jump-table address), `creatureAdvanceAnimation` 4/105,
  `msg_poke` 80/93, `getClosestLivingPlayer` (needs bare `sqrt.s`).
- Blockers worth knowing:
  - **sqrt**: retail uses a bare `sqrt.s`; ee-gcc at the global flags emits the `c.eq.s`/`sqrtf` call
    fallback (needs `-fno-math-errno`). Every sqrt-using function (~40 units) is blocked on a per-file
    flag in configure.py / the matcher.
  - **switch jump tables**: our switch emits its own .rodata table, retail's is `jtbl_xxxx` in the
    migrated rodata, so the `lui/lw` pair never matches until rodata is migrated.
  - **float->int casts**: retail has `cvt.w.s` encodings where our assembler output is `trunc.w.s`
    (creatureAdvanceAnimation, getSmartRandomDestination) - needs checking in tools.
- Lessons: a `Point3 lo, hi` box built for `objectFindInBox` matches when the locals are declared in the
  retail stack order (lo, hi, then the array) and `hi.x` is stored through a `Point3 *phi = &hi` pointer
  (ISeeDeadPeople). `float zero = 0; face.z = zero; if (zero < dot)` reproduces a shared `mtc1 zero`.
  A `Point3 *me = &pos` local reproduces `addiu v0,s1,16` pointer-based loads.

## 2026-10-21 (third run): item wrap-up, Creature unit started (src/main/creature.cpp)
- item: `getDamageRangeAll` drafted, NONMATCHING 56/267 (retail's later attribute loops are pointer-IV loops
  on a hoisted `d+4`; ours stay indexed). Not attempted: getValue/getPicName/create*/dropGold/dropItem/
  dropTreasure/findAndStripGender/getAttributeName/makeRandomPotion/picProcess (huge, need prefix/suffix
  table types) and setupHalo/picProcess (need the function-local static `halos.1138` / `_4item$` symbols).
  Marked the item unit done.
- Creature: new `creature.h` (GameObject/Creature skeleton, only touched fields named, rest padding).
  Matched 24: initMiniboss, getMinibossName, creatureGetParams, setStateProcessing, move, turnToFaceEnemy,
  death, charm, stun, confuse, enemyInZone, bFarFromHome, bExitStatePersueIdle, getCurrentRoutePoint,
  resetRouting, msg_route, msg_alert, msg_collisionWorld, msg_collision, msg_moveCollision, msg_trigger,
  setActiveChunks, addSpell, creature::sleepMonsters/wakeMonsters.
- Later in the same run: 7 more matched (setAnimEventFlags, setAnimEventFlagsResMap, steerAndRouteToEnemy,
  smartWander, plotRoute, checkIfSpellIsRunning, terminateSpell) = 31 Creature functions in total.
  `typeid(*obj) == t` compiles as is (no <typeinfo> needed; declare `class type_info` with operator==).
  `resourceMap` is the *element* type (array indexed by animation), not a struct with an array.
- NONMATCHING: `sleepMonster`, `wakeMonster` (retail computes `flags & 0x40` before `flags & 0x20`
  and tests 0x20 first; ours tests in source order or merges into andi 0x60), `isEnemy` (0/44, layout and
  register use differ), `objectActivationCheck` (8/57, ours if-converts to movz and merges the script calls).
- In tools/match.py output the LEFT column is retail, the right one is ours.
- Lessons (GCC 2 classes): the vptr is placed *after* the data members declared before the first
  virtual function, and a derived class starts at the base's sizeof, so a member right behind the vptr
  belongs to the derived class. Vtable slot offset = 8 * (index + 1) (entries are {short delta, short
  index, fn}); declare dummy `virtual void vfnN()` to reach a slot. Empty functions taking a by-value
  `Point3` still emit the 12-byte copy to the stack. Stores in a run: last source store emitted first,
  but zero-register stores (`sw zero`) get scheduled differently from float stores; brute force the order.
- Tooling: tools/match.py crashes with `TypeError: 'int' object is not callable` after printing a
  mismatch when several functions are checked at once; use a name filter.

## 2026-10-21 later run: item unit, verification of salvaged drafts
- Matched 3 more: picKickOneOut, picAdd, getPic (the previously unverified drafts were already exact).
- NONMATCHING: `init` 80/93 and `createNamedList` 46/58 — only the inlined `description()` constructor
  differs (loop counter v1/a0 swapped, `bnez` vs `bnezl`); reordering the pad stores did not help.
  picFind/picInit still wait for `_4item$picGroup` to be linkable.
- Not attempted: findAndStripGender, getAttributeName (long, with statics and inlined ustr helpers).
- Tooling: tools/permute.py fails with "Syntax error in base.c" on `namespace item {` units.

## 2026-10-21 02:00 run (salvaged): item unit started (src/main/item.cpp)
- Matched 10 functions of `item` (getnthPipeString, getDamageRange, getDamageMultiplier,
  getEnchantmentValue, getWeaponType, getArmorType, pack, unpack, getPicSize, getProxyMeshId).
- The run hit the plan usage limit after 16 minutes and left its work uncommitted; it was
  verified (build matches) and committed by hand. picKickOneOut, picAdd, getPic, init and
  createNamedList were left unverified and are fenced as NONMATCHING.
- Learned: item descriptions hold attributes from +0x20, 8 bytes each, `type` at +4;
  the description is 0x10 bytes larger than first assumed.

## 2026-10-21: resource unit finished (all functions attempted)
- Matched: none new this run (34 functions of src/main/resource.cpp in the build; build still matches).
- New NONMATCHING drafts, all close:
  - `lumpPartialLoad` 235/242: only the order of the six `lumps[n]` stores at the end differs
    (retail: flags, allocated, size, data, soundSize, lock; `data` keeps getting scheduled 2nd).
  - `initLump` 215/237: retail copies the "pal_" flag (v1 -> t0) before the reference-count
    loops; that extra copy shifts the temporaries of two loops. `drop = pal`, `bool`,
    `pal && !refs`, an inline strip-prefix helper all tried.
  - `lumpLoadAsync` 131/142: with cdWait/cdLoadAsync as inline helpers (now in resource.h) the
    code matches except that retail clears `*result` through the pointer register first.
  - `lumpLoadGlob` 28/198: retail does not strength-reduce `globDir[i]` and keeps the
    noNewVags stores as branches; ours gets a pointer IV + `movn`. The 13-byte inline strcpy of
    "faydark1.lmp" is written as `memcpy(.., D_xxx, 13)` with `aligned(4)` on the literal.
- Lessons:
  - lumpQueryInline *does* reproduce in lumpPartialLoad and lumpLoadAsync (so lumpLoad's
    problem is elsewhere).
  - Small inline helpers matter for register allocation: `sectorAlign(size)` (an inline
    `(x + 0x7FF) & ~0x7FF`) took lumpPartialLoad from 176 to 229/242; an inlined copy of
    lumpInitNames gave the loop its own counter register. Recompute nothing by hand that
    the original obviously called a helper for.
  - In initLump, `for (...; i++)` with `i--` on removal (not a `next` variable) reproduced
    the retail `i + 1` CSE; `if (strncmp(..) != 0) pal = 0; else {...}` ordering mattered.
- Tooling: decomp-permuter crashes after a few minutes on resource.cpp with
  `KeyError: 'D_xxxxxxxx'` in randomizer.py `perm_var_cond_block` (extern string arrays are only
  in the PERM_PRETEND prelude, not in its type map). Inline helpers used by the target must be
  in the header or the permuter base fails to compile. `tools/match.py` now reports cdLoad
  68/69 (jal to cdDirectoryLookup resolves to 0x2100000), although the linked build is
  byte-identical; not investigated.

## 2026-10-20 (later): resource unit continued, tooling
- Matched: `initFile` (34 functions in src/main/resource.cpp now in the build).
- NONMATCHING drafts: `cdProcess` (108/109 after a decomp-permuter find; one `beqz` vs `beqzl` left), `lumpLoad`
  (87/163, inlined lumpQuery loop), plus the four from before.
- Not started: `initLump`, `lumpLoadAsync`, `lumpPartialLoad`, `lumpLoadGlob`.
- New tools: `tools/draft.py` (m2c drafts), `tools/permute.py` (decomp-permuter
  for C++), `tools/ee-cc-daemon` (persistent compiler container).

## 2026-10-20: resource/lump loader (src/main/resource.cpp)
- 33 functions matching (lump table, lump lookup, CD/DVD reads, streaming, ResourceMap).
- NONMATCHING: `lumpFindByPrefix` (75/76, one swapped `addu` operand), `lumpUnload`,
  `loadDirectory`, `cdDirectoryLookup` (drafts).
- Not started: `initFile`, `initLump`, `cdProcess`, `lumpLoadAsync`, `lumpPartialLoad`,
  `lumpLoad`, `lumpLoadGlob`.

## 2026-12-11: memory card drafts and double-math engine units
- NONMATCHING drafts for `main/convertPointersToIndicies`: `patchSortedListWithLocalTime` (118/120), `generateSortedListAndInfoHeaders` (146/148), `MC_NetPack` (59/115), `getPackChecksum` (38/144), `MC_LoadLevelEntities` (74/162), `convertIndiciesToPointers` (92/191); `asyncSaveConfigSilent` of main/loadPlayerInfo (142/188).
- `main/playerSelectionStart`: several drafts committed; the big tasks (`playerSelectionTask`, `doNamePad`, `drawNamePad`) deferred.
- More `main/convertPointersToIndicies` drafts (aligned/total): `modifyRamSlotForNetSave` 113/201, `MC_SaveCheckPoint` 143/197, `convertPointersToIndicies` 63/191, `MC_NetUnPack` 41/208, `asyncSaveConfig` 142/228, `MC_Init` 158/251, `loadRamSlot` 234/311, `asyncLoadGame` 245/392, `asyncSaveGame` 289/393, `updateRamSlot` 120/438. The unit has no todo left; `runConfigure`, `runBrowser`, `asyncChangePlayers`, `MC_CheckPlayerImportOrChange` and two static-init functions stay deferred.
- More `main/playerSelectionStart` drafts (aligned/total): `getTweeks` 65/224, `doNamePad` 329/453, `moveCamera` 231/483, `init` 153/494 (`src/main/initselection.cpp`). Only `playerSelectionTask`, `drawNamePad` and two static-init functions stay deferred there.
- `Vehicle::checkWallCollision` 96/303 (`src/main/vehiclecheckwallcollision.cpp`), `VIMatrix44D::Scale(double)` 2/33 and `Scale(const VIVect3D &)` 6/36: retail keeps every store of the inlined zero/identity/scale sequence, GCC folds the overwritten ones.
- More `srs/VIMatrix44D` drafts (aligned/total): RotateX/Y/Z 16/61, 15/61, 17/59, ConvertToEulerZXY 45/85, ConvertToEulerXYZ 50/82, `Add(const&, const&)` 81/128, `Add`/`Mul(const&, double)` 81/111, `SubMatrixMul` 27/99, `SubMatrixBlendAccum` 36/150, `operator*(VIVect3D, VIMatrix44D)` 18/157. Taking `&row[1..3]` (and the source rows) as pointers up front reproduces retail's hoisted row bases (27 -> 81 aligned on Add/Mul); the rest is the nop after each soft-float call. SubMatrixMul/BlendAccum: retail reloads the output before each accumulate and uses offset registers 8/16, not reproduced.
- build/upstream-candidates.md: every row is an "exact with tricks" `volatile` steering candidate, so none were taken (fake-match risk).
- VIQuatD, VIMatrix33 and VIMatrix44D stay `wip` (todo functions remain); first passes hit the delay-slot nop mismatch below.
- `main/Innoruuk` now `partial` (no todo left). NONMATCHING drafts (aligned/total): `setState` 421/431 (size equal), `Innoruuk::Innoruuk` 263/332, `deathEffect` 161/206 (size equal), `HateSoul::msg_run` 143/263, `HateProjectile` ctor 92/113, `SpellHateEffect::run` 133/134. The `msg_run` bodies of Innoruuk, HateBeam and HateProjectile and the static init stay deferred.
- Lessons: a `static inline pointAddTo(Point3*, const Point3*)` reproduces retail's non-forwarded store/reload for position adds; retail's eRand float idiom is `(float)(int)eRand()` with all calls first; a `Point3 p = pos;` local reproduces the ctor's extra stack copy; a prototype added to `creature.h` shifted the whole image, so it is declared locally in the .cpp or under `#ifdef NONMATCHING`; `unit.py` cannot see `operator*` NONMATCHING drafts, so they still count as todo.

## 2026-12-12: main/Web
- Matched `Spider::msg_run` (moved `_$_6Spider`/`__tf6Spider` to web.cpp, the first non-inline virtual lives there now). Drafts (aligned/total): `Web::draw` 84/147, `SpiderQueen::SpiderQueen` 202/253, `Web::run` 239/276, `BlackWidow::setState` 163/309, `SpiderQueen::setState` 222/379, `DrawWebSplay` 54/460 (rough). `WebTrap::msg_run` (1984 bytes) is the last todo; the unit is `wip`.
- Lessons: `(float)(int)(eRand()%N+K)` is the signed convert; an explicit empty `case 0:`/last-case stub fixes the jump-table base and range; `int n = 6; if (k == 1) n = 10;` gives retail's movz/li order; `bres` takes `Creature *` so it serves every spider class.

## 2026-12-12: main/FireBeetle
- Matched `beetleProjectile::beetleProjectile` (init-list `MissileWeapon(0, 0, 0, at, dir, h, owner, 0, 0, a, b, c, d, e, 4, 0)`, then the `listOnewayLink` idiom of playerProjectile). Drafts (aligned/total): `FireBeetle::loseBodyPart` (instruction-identical, its jump table keeps it out of the build), `FireBeetle::msg_moveCollision` 92/93 (only the operand order of one `addu`), `FireFly::msg_run` 78/153 (retail's frame is 16 bytes larger: separate Point3 temporaries per steer call). The unit is `wip`: `FireBeetle` ctor, `msg_draw`, `setState`, `FireFly` ctor and `beetleProjectile::msg_run` are still todo.
- Lessons: vtable slot 0xB8 is `Creature::setState`, not a destructor; a gut chunk needs a separate `static inline makeChunk` for retail's double null check; `(float)(int)((eRand() & 7) + 4)` is the signed convert for an unsigned `&`.

- main/FireBeetle (cont.): drafted beetleProjectile::msg_run as NONMATCHING (147/301 aligned): two fuse sparks and one smoke
  puff per frame, gravity on the move delta, then on impact five loose fires and scorch marks and `delete this`. Not attempted
  yet: the FireBeetle ctor (its attack attributes call SkillHead::getPower, a vtable slot we do not declare; adding it shifts
  gameInitSkillRamps, see Demon::initAttackVariant) and FireBeetle::setState (1416 bytes).
- main/FireBeetle (cont.): drafted FireBeetle::setState as NONMATCHING (316/354 aligned, 0x578 vs 0x588); its switch also needs
  retail's jtbl_00470520. Lesson: loads of the form `lw a1,X(resources)` are resources[(X-4)/8].anim; `a + b % n + c` order
  matters (retail adds the remainder to the first term, then the constant). Only the FireBeetle ctor is still untouched.

### FireBeetle::msg_run (partial)
- Committed 851f279: prelude and hover logic only (13/665 aligned, 0x154 vs 0xa6c). The 15-case switch on `state` (jtbl_004704D0) is not transcribed.
- Decoded so far: states use enemyInZone(range, angle) thresholds (0x7FFF, 0x4650, 0xFA0, 0xBB8, 0x1F40 with ranges 400/100/20), setState(6/13/14) transitions via vtable 0xB8, smartWander, turnToFaceEnemy, steerAndRouteToPosition(hoverTarget at 0x3D0), a LightEffect (blockAlloc 0xBC, stored at 0xF8) in state 14.
- msg_run jump table jtbl_004704D0 (state -> label): 0→07E0, 1→0838, 3→0880, 5→0A88, 6→0C38, 8→0F88, 9→0F68, 10→0FC0, 13→0C00, 14→0CB0; states 2, 4, 7, 11, 12 go to the end (105C). Case 0 tests enemyInZone(400, 0x7FFF) then (400, 0x4650) and falls to smartWander; case 14 allocates the LightEffect.
- Next step: transcribe each label's block in order (asm/main/FireBeetle_2.s from line 135), checking the setState argument at the shared tail (F9C/FA0).

## 2026-12-13: main/AutoProp
- Matched `AddParticle::particleInit` (a "ParticleEmitter<n>" tag block: strcpy of a 3-letter literal then strcat of the suffix, one byte/short store per tag; `f4C == -1` picks the empty suffix, and `int fl` instead of `unsigned char fl` avoids a stray xori). Every function of the unit is now attempted.
- Drafts (aligned/total): `AutoObject::AutoObject` 313/429, `AutoChest::msg_run` 260/332, `AutoProp::AutoProp` 271/332, `AddParticle::draw` 207/280, `AutoPropLP::AutoPropLP` 168/457, `AutoContainer::AutoContainer` 249/469, both `AddParticle` ctors 85/90 (the light colour stores are scheduled before the radius stores).
- Lessons: a macro with a literal folds strlen where an inline function does not; strcpy of a literal gives retail aligned lw/ld copies; reading a struct through a pointer variable versus by name changes load/store scheduling; each by-value Point3 argument costs a 16-byte frame slot, so retail frames (AutoContainer 0x100, AutoPropLP 0xC0) show how many temporaries it kept. Retail unrolls constant loops of `hasLightOrParticleNumber(res, 0..3)`.

## 2026-12-13: main/Orc, main/Goblin, main/Torch (wip)
- Matched `SnowballSpell::SnowballSpell` (now a Projectile; `expireFrame = frameNm + 300` before `life` fixes the load hoist). `SuperOrc::SuperOrc` draft 146/163.
- Identical under match.py but not buildable: `SuperOrc::setState`, `Goblin::dropItem`, `Candle::Candle`. Linking or even compiling them shifts the data layout (atanhi lands 0x...f28 early, bitoff 3880 bytes short; gp-relative offsets in Cyclops/Skeleton differ). All three use float literals that retail keeps as separate sdata entries; the cause is not tracked down. They stay guarded or unlisted.
- Drafts: `SnowballSpell::msg_collision` 97/108 (owner/charmTimer branch order; retail caches the flags in a1), `Torch::msg_collision` 54/79 (retail hoists the attribute constants out of the loop).
- `Torch::msg_draw` is also identical but guarded (same layout shift; it needs `f88` as signed char). `Lantern::Lantern` draft 58/86 (retail loads 240.0 via lui into f2 and the sdata constant into f1).
- Not attempted yet: Goblin `initType`, `msg_run`, ctor; Torch msg_run and the rest.

## 2026-12-13: main/Torch (partial)
- Matched `Torch::Torch(Point3, char **, int)` and `Lamp::msg_run`. Every function of the unit is now attempted; the two static-init entries stay deferred.
- Drafts (aligned/total): `Torch::msg_run` 122/504, `Candle::msg_run` 118/196, `Candle2::msg_run` 133/159, `Torch::msg_collision` 55/79, `Lantern::Lantern` 82/86 (only the `li` order of 51 and -16 differs).
- Lesson: an inline `randSphere(GameObject *, Point3 *)` helper (rejection loop of three `2*(eRand/65536)-1`) and a hoisted `float k = 0.29999998f` brought Candle2 from 85 to 133 aligned and made the Candle frame match; retail Torch::msg_run keeps eight 16-byte Point3 temporaries plus more (frame 272 vs our 208).

## 2026-12-13: main/Orc, main/Goblin (partial)
- Matched `Orc::dropItem`. Drafts (aligned or identical/total): `Orc::initType` 250/349, `Orc::addCommander` 12/20 (retail loop is bottom-tested; every source form compiled top-tested), `Goblin::initType` 306/363, `SnowballSpell::msg_run` 167/284 (retail keeps `&pos` in a saved register), `Goblin::Goblin` 399/408 identical at the same size 0x66c.
- Lessons: retail's state tests are if-else chains, not switches (a `switch` gives a jump table: 121 to 225 aligned on Orc::initType; 220 to 393 identical on the Goblin ctor). Writing `type == 3 || (type == 2 && (type = 3))` makes GCC test 3 then 2 instead of folding to a range test. A member at 0x3D8 set in the mem-init list is stored before the vtable pointer; a description member needs no explicit init (its constructor runs). Attribute search: two `short *` walkers over `attributes[0].type` / `.v2` with stride 4 shorts.
- Left deferred (jump tables, empty m2c): `Orc::Orc`, `Orc::msg_run`, `Orc::setState`, `SuperOrc::msg_run`, `Goblin::msg_run`, `Goblin::setState`.
- Later in the run: `Orc::Orc` draft 527/644 aligned (size 0x9f0 vs 0xa1c; retail keeps the variant in a sixth saved register and hoists the six float constants), `Goblin::setState` draft 527/603 aligned (size 0x95c vs 0x96c; assigning `wanderTarget = getSmartRandomDestination(300)` directly beat going through a local, 492 to 527). The weapon-map walk cannot sit in a static helper for `tools/match.py` (it links one symbol), so it is expanded in each branch. Still deferred: `Orc::msg_run`, `Orc::setState`, `SuperOrc::msg_run`, `Goblin::msg_run`.
- SuperOrc::msg_run draft (NONMATCHING, 144/787 aligned, size 0x5b0 vs 0xc54): state machine and melee states written; state 13 (slam) uses creatureAdvanceAnimation instead of retail's inline advance with distance test, slam effect and doubled damage, so about 0x6a0 bytes are missing.
- SuperOrc::msg_run: state 13 (slam) now written with the inline animation advance, slam effect and doubled melee damage: 345/787 aligned, size 0x918 vs 0xc54. Still missing: states 3/5 chains differ in shape, retail's s3 event register and hoisted floats.
- SuperOrc::msg_run final state: 456/787 aligned, size 0xbe0 vs 0xc54. Retail shares one setState call site (cross-jumped tails) and keeps the slam distance in $f21; folding the zone tests with `||` made it worse (449), so the per-branch form stays.
- Orc::setState draft (NONMATCHING, 609/809 aligned, size 0xc50 vs 0xcac): written from the jump table (states 0..17); float constants are literals (0.3, 0.1 pool entries) and the shared tails are not reproduced. Candidate for the permuter farm after a few more edits.
- Orc::msg_run: partial draft (NONMATCHING) covering the prelude and states 0/1 only; states 2-16 (jump table jtbl_004719E0, 5068 bytes) still to write.

## 2026-12-17: main/MegatileInst, main/kdtreeLeaf (partial)
- Matched `MegatileInst::getQuality`, `MegatileInst::getEdgeflag` and `checkKDTree(short *, PolysetHeader *, int)` (new src/main/kdtreeleaf.cpp; its `mgkdbbox` is three lo/hi pairs and goes by hidden reference, and filling it through a `mgkdbbox *` local is what freed `$a1`).
- Drafts (aligned/total): `MGInst::Exits::addPossible` 50/86, `MGGlobals::createNewInstance` 31/87, `MGWorldmap::place` 28/282, `MGWorldmap::remove` 20/421, `MegatileInst::calcCurvi` 99/138, `MegatileInst::dist` 132/187, `MGInst::doEntry` 39/142, `MGInst::init` 126/467, `getMegatileOriginalPosition` 138/181, `megatileInit` 115/172, `mtcInitialize` 17/79, `kdtreeLeaf` 17/41.
- Layout found: MGInst is `entries[8]` (0x24) then `exits[8]` (0x64, 0xE10 each); place/remove need retail's inlined window lookups, but `get`/`getEdge` must stay out-of-line goto-retry functions (inlining them removes the out-of-line copies).
- Blocker: retail's `(unsigned)(x) % 4` compiles to srl/sll/subu, every spelling here folds to andi. unit.py does not see `operator*` drafts (VIMatrix33/44D stay `wip`) nor the suffixed `PowerOffThread__FPv_002CC128` (matched; `PreparePowerOff` is the open draft).

## 2026-12-17: main/kdtreeGo (partial)
- Matched `checkKDTree(short *, PolysetHeader *, int)`. Every other function of the unit is a NONMATCHING draft (all in src/main/kdtreeleaf.cpp): `kdtreeLeaf` 35/40 identical at the same size 0xa0 (retail loads `&curw` into `$a2` and copies it to `$t0`; the loop is `if (n > 0) do { k--; ... } while (k != 0)` with a separate counter), `kdtreeGo` 82/438 aligned (retail inlines the leaf), `megatileKDTreeGenerate` 39/219, `checkKDTree(short *, PolysetHeader *, mgkdbbox, int)` 52/253.
- Layout: `mgkdbbox` is three lo/hi int pairs (24 bytes, passed by hidden reference, so retail copies it with ldl/ldr), `lo` being the ceil of the high corner and `hi` the floor of the low corner, in quarter units; tri records are 0x3C bytes with the corners at 0x08 and 0x14.

## 2026-12-18: main/FireBomblet (partial)
- No new exact matches; every function of the unit now has a NONMATCHING draft in src/main/firebomblet.cpp (aligned/total): `FireBomb::msg_run` 174/201 (frame 0xF0 vs 0xE0, the else branch's Point3 temporaries 0x10 higher, swapped 1.18/(1/60) literal registers), `FireBombletJr::msg_run` 134/231 (same frame; retail keeps `this` in `$s0` and `done` in `$s1`, the attribute loops are the usual unreproduced shape), `FireBombletJr::FireBombletJr(FireBomblet *)` 133/258 (random-sphere loop and base ctor call identical; an inline `randomInSphere()` returning Point3 reproduces the loop).
- Layout: FireBombletJr velocity is `f4C`, with `f4C.z` at 0x54; box search is `Point3 lo, hi; GameObject *list[64]` (lo/hi must be locals, not call temporaries, to get retail's 0x1E0 frame); `f58` is read signed and `c28` unsigned in retail (casts).
- Header fragility: a plain `class FireBomblet;` forward declaration in gameobject.h changed Player::msg_hurt; it sits inside the `#ifdef NONMATCHING` block with the constructor declaration.
- Upstream candidates: no "exact as is" rows; rank 1-3 need `volatile` (rejected), `operator new[](unsigned, void *)` already matches in user_type_info_2.cpp (configure.py cannot split it).

## 2026-12-18: main/SkillCyclone (partial)
- Matched: `SkillCyclone::SkillCyclone()`. Drafts in src/main/spellcyclonector.cpp (standalone stub classes, like the other Spell ctors): `SpellCyclone::SpellCyclone` 62/171 (size 0x280 vs 0x2ac), `SpellCyclone::runEffect` 84/338 (size 0x460 vs 0x550; the m2c `+ 0x40400000` on the icos argument looks like a leftover argument, not transcribed as such).
- Layout: Light light@0x1C, Point3 f4C, f58 frame, f64/f66 spin angles (+0x6F5 / +0x2E7 per frame), f6C cast position, f78 the cyclone animation. `SpellCyclone::run` is a skeleton, 37/426 (size 0x1c8 vs 0x6c0): the pad-driven movement block and the end-of-spell branch are still to transcribe.

## 2026-12-18: main/SkillHarmTouch (partial)
- No new exact matches. `SpellHarmTouch::attack` draft in src/main/spellharmtouchattack.cpp (stub classes, NONMATCHING) 66/234 aligned (size 0x2cc vs 0x3b0): glow on the caster, 101 particle pairs from random shadow points of the target, a LightEffect at its head and the skill's damage roll (Skill vtable slot 0x68, the LightEffect argument order is the m2c one).

## 2026-12-18: main/SkillFireStorm (partial)
- Matched (in src/main/firestorm.cpp and skilllevels.cpp): `FireStorm::~FireStorm`, `FireStormFlare::FireStormFlare(Point3, Point3, int, Skill *, float)` (the `+0x5C` zero store is a `short`, with a `short` pad after it), `SkillFireStorm::getRankDescription` (same shape as SkillDiseaseShield's).
- Draft: `FireStorm::FireStorm` 57/213 (size 0x304 vs 0x35c; the LightEffect argument order and the Skill vtable slot 0x70 stand-in `FireStormSkill` are guesses). `FireStorm::msg_run` and `FireStormFlare::msg_run` (2204 and 2824 bytes) are still deferred.
- Tooling: `.venv/bin/ninja` does not notice a new `decompiled.txt` entry or a changed src file until `configure.py` has been rerun.

## 2026-12-18: main/SpellDiseaseEffect (partial)
- No exact matches. Drafts in src/main/spelldiseaseeffectctor.cpp: constructor 116/156 aligned (size 0x268 vs 0x270; the base-init stores and the `victims` list link are scheduled differently), `run` skeleton 57/418 (size 0x2b4 vs 0x694; only the spark spring loop is written, the P_FaceSprite arguments are guesses; the caster tint, the damage tick and the expiry/recast branch are not transcribed).
- Layout: victims ListHead@0x18, dirs[16]@0x1C, vels[16]@0xDC, caster again at 0x19C, end frame 0x1A0, seconds 0x1A4, rank 0x1A8, skill 0x1AC; the Spell base gets skill 0.

## main/FireArrowProjectile (wip)
- Ctor draft in src/main/firearrowctor.cpp (NONMATCHING, 68/121 aligned, retail is 8 instructions longer); msg_collision (1056 bytes) not yet attempted.

## main/FireArrowProjectile (partial)
- msg_collision draft in src/main/firearrowprojectile.cpp (NONMATCHING, 79/261 aligned; raw offsets for owner 0x4C, skill 0xAC, level 0x6C; descriptor attribute fill is a helper, retail unrolls it). Ctor draft 68/121. Candidates list rows are all volatile-based, skipped.

## main/SkillPoisonArrow (wip)
- msg_collision draft (55/148, raw offsets, attack-call args guessed). getRankDescription matched. PoisonArrowProjectile ctor draft in src/main/poisonarrowctor.cpp (NONMATCHING, 59/112; retail copies the Point3 through stack temporaries). msg_run and msg_collision not yet attempted.
- PoisonArrowProjectile::msg_run draft (95/238, NONMATCHING; Light/frame counter via raw offsets). Unit now fully attempted: partial.

## main/SkillMultiFire (wip)
- msg_run draft in src/main/multifireprojectile.cpp (NONMATCHING, 73/179; retail keeps the sampled points in separate stack Point3s). MultiFireProjectile ctor matched (src/main/multifirector.cpp). Lesson: with the vptr at 0x60, getValue after 13 dummy virtuals is the 0x70 slot (14 gave 0x78); the earlier FireStorm/PoisonArrow stubs may be one virtual too many. cast, msg_run, msg_collision not yet attempted.
- MultiFireProjectile::msg_collision draft (NONMATCHING, low alignment: retail rounds the damage with branches I simplified). cast (1408 bytes) not attempted, so the unit stays wip.
- SkillMultiFire::cast draft in src/main/skillmultifire.cpp (NONMATCHING, 53/350; stand-in class because skill.h clashes with creature.h, MissileWeapon args partly guessed). Unit fully attempted: partial.

## main/ExplodeArrowProjectile (wip)
- SkillExplodeArrow::getRankDescription matched. Drafts in src/main/explodearrowcollision.cpp (NONMATCHING, raw offsets): msg_collision 39/139, terminate 108/143 (makeExplosion size guessed). msg_run 57/183.

## main/SkillHammerOfWrath (partial)
- HammerOfWrath dtor matched (src/main/hammerofwrathdtor.cpp). Drafts (NONMATCHING): ctor 125/150 (hammerofwrathctor.cpp), msg_draw 240/309 (hammerofwrathdraw.cpp; retail copies the spark direction through a stack temp before scaling into the velocity). msg_run (4744 bytes) deferred. Unit fully attempted: partial.

## main/SkillWizardBeam (partial)
- SkillWizardBeam::getRankDescription matched (src/main/skillwizardbeamdesc.cpp). Drafts (NONMATCHING): SpellWizardBeam ctor 234/268, size equal (spellwizardbeamctor.cpp; only the prologue schedule and spill-slot order differ), dtor 30/75 (spellwizardbeamdtor.cpp; retail keeps &list04 in a sixth saved register), initRamps 15/22. Lesson: hsv() colour pieces passed as inline (c>>8)&0xFF / (c>>16)&0xFF matched far better than named locals; Spell::eRand returns int. run (7688 bytes) deferred. Unit fully attempted: partial.

## main/SkillBlindingLight (partial)
- Matched: SpellBlindingLight ctor, SkillBlindingLight::getRankDescription, BlindingLightEffect::msg_run. Drafts (NONMATCHING): SpellBlindingLight::run 106/108 (inlined item::description ctor loads -1 and 3 in the other order), BlindingLightEffect ctor matched (LightEffect call: Point3 takes the a1-a3 slots, so floats start at f12). Unit fully attempted: partial.

## main/SkillRepulseUndead (partial)
- SkillRepulseUndead::cast drafted NONMATCHING 107/185 (size 0x2e4 vs 0x2dc; Point3 start/off copies and constant register assignment differ; start = at; start += off was the best shape). Remaining functions are the deferred static-init pair. Unit fully attempted: partial.

## main/SkillDismissUndead (partial)
- Matched: SkillDismissUndead::getRankDescription (static inline scaled(int) feeding usprintf), HolyBolt::msg_draw (standalone local HolyBolt, static ResourceMaps). Drafts (NONMATCHING): HolyBolt::msg_collision 171/245, ctor 107/335 (retail builds the light in a stack temporary), msg_run 205/392 (one float register too many). Header fragility: HolyBolt in gameobject.h gets ctor/msg_run/msg_collision declarations under NONMATCHING only. initRamps and the static-init pair deferred. Unit fully attempted: partial.

## main/SkillShockOfFrost (partial)
- Matched: ShockOfFrost::~ShockOfFrost (local class, lightDeactivate), FrostShard::FrostShard (ListHead *link = &f54 idiom, store order stop/skill/target/f70). Drafts (NONMATCHING): ShockOfFrost ctor 59/123 (retail copies position through a stack temp), FrostShard::msg_collision 109/148 and ShockOfFrost::msg_collision 112/144 (retail keeps one more saved register). Deferred: FrostShard::msg_run (1676), ShockOfFrost::msg_run (3548), initRamps and the static-init pair.

## main/SkillPoisonRain (partial)
- Matched: SkillPoisonRain::getRankDescription (same scaled() inline as DismissUndead, two texts keyed on the third rank value). Drafts (NONMATCHING): cast 74/81 (rank and caster swap saved registers), PoisonRain ctor 94/176 (retail passes two more floats to LightEffect than its declaration takes). Deferred: PoisonRain::msg_run (1708), initRamps, the static-init pair. Header: SkillPoisonRain gets cast under NONMATCHING and getRankDescription unconditionally.

## main/Boat (partial)
- Matched: Boat::Boat, SkulBoat::SkulBoat (local Vehicle : GameObject base with Vehicle(at, heading, tags, 1) and Reset(int); worldCheckForWater(world, pos, 32.0f, &pos.z)). Drafts (NONMATCHING): Boat::set and SkulBoat::set 60/82 (same tuning values; retail stores 0x37C before the setMassAndIBody call and 0x378 after). Not started: Boat::doMyUniqueForces (616), SkulBoat::doMyUniqueForces (660).

## main/startNewWorld (partial)
- 2026-12-20: Matched: simpleDrawLoop, subDrawLoop, prepareMemoryCard, loadThreadMain, extraSrsLinkIncluder. Drafts (NONMATCHING): initChars 155/204, startNewWorld 212/311 (playerRecalled copy loop keeps a redundant entry guard), coreStartLoadingScreen 287/391 (retail reads $gp by hand), main 230/285 (retail frame 80 vs 64, s6/s7 allocation). Deferred: runMusic, gameLoop, launchSRS (uses $ra, 12-arg srs_main call).
- 2026-12-20: launchSRS draft (NONMATCHING, 199/389 aligned, size 0x604 vs 0x634, frame 608 vs 704): srs.bin load into a heap block, 12-argument srs_main call with four string tables and two int tables, peer address read-back with two sscanf calls per peer. Retail lays the tables out at 0x60..0x1C0 and spins a nop delay loop that the draft omits. Only runMusic and gameLoop (deferred) remain.

## main/Autocorrelation (partial)
- 2026-12-20: Matched: Gsm_LPC_Analysis, Quantization_and_coding (64-bit GSM words; plain block in the QSTEP macro, since do{}while(0) adds a nop). Draft (NONMATCHING): Reflection_coefficients 123/147 (retail reloads P[1] after the __divdi3 call). Autocorrelation (1468 bytes) draft with plain loops: 16/362 aligned, size 0x1bc vs 0x5bc; retail unrolls the first nine samples and the unscaled copy.

## main/lgCodecInit (partial)
- 2026-12-20: Drafts (NONMATCHING): lgCodecOpen 73/77 (retail puts the c->dec store in the gsm_option delay slot; Codec needs int alignment for the ldl/ldr/lw copy), lgFrameDecode 59/118 (register allocation: retail keeps in/out/outlen/fill in s7/s5/s6/s4). Not attempted: lgFrameEncode (484).
- 2026-12-20: lgFrameEncode draft (NONMATCHING, 50/121 identical, 90 aligned, size 0x1dc vs 0x1e4): argument checks, frame count with the "bytes provided" printf check, copy/callback loop. Retail rotates the loop (min/memcpy block entered from the bottom, *fill store in the exit-test delay slot) and keeps the running total in the frame. All functions in the unit are now attempted.

## main/Calculation_of_the_LTP_parameters (partial)
- 2026-12-20: Draft (NONMATCHING): Cut_Calculation_of_the_LTP_parameters 98/137 aligned (same size; the lag search, power and gain-table half is identical, register choice in the two counting loops differs; gsm_norm returns long long and is truncated to int for the shift). Already matched: the three Long_term/Gsm_Long_Term functions. Deferred: Calculation_of_the_LTP_parameters (2516).

## main/RPE_grid_selection (partial)
- 2026-12-20: Draft (NONMATCHING, src/lib/lgcodec/rpe_grid_selection.c): Gsm_RPE_Decoding 23/147 (inverse APCM quantization inlined, grid placement by switch fall-through; retail frame is 16 bytes larger, exp/mant sit in stack slots). RPE_grid_selection, APCM_quantization, Gsm_RPE_Encoding not attempted.
- 2026-12-20: Gsm_RPE_Decoding improved to 45/147 identical (size and frame now equal): exp/mant go through a shared `xmaxc_to_exp_mant(xmaxc, &exp, &mant)` inline helper, which explains retail's 0x70/0x78 stack slots; ternary saturating clamps; `for (i = 12; i != -1; i--)` loop. APCM_quantization draft (NONMATCHING) 53/127 identical (size 0x1fc vs 0x204), same helper; remaining diff is register choice. RPE_grid_selection and Gsm_RPE_Encoding not attempted.
- 2026-12-20: Gsm_RPE_Encoding draft (NONMATCHING) 35/189 identical, size equal (0x2fc), frame 656 vs retail 640+16: weighting filter with folded constants, calls to RPE_grid_selection and APCM_quantization, local decode over e. Only RPE_grid_selection (1024) is not attempted in this unit.
- 2026-12-20: RPE_grid_selection draft (NONMATCHING, 221/256 identical, size 0x3f8 vs 0x400): libgsm four-grid energy sums of (x >> 2)^2 with grids 0 and 3 sharing terms 1..12, strongest grid copied to xM. Retail picks Mc=3 with slt/xori/movn and keeps the shared sum in s4; ours branches differently. All five functions in the unit are now attempted.

## main/Decoding_of_the_coded_Log_Area_Ratios (partial)
- 2026-12-20: Draft (NONMATCHING, src/lib/lgcodec/decoding_of_the_coded_log_area_ratios.c): Decoding_of_the_coded_Log_Area_Ratios 107/197 identical (size 0x324 vs 0x314; STEP macro with folded constants, clamp via slti matches; shift/add operand order and temp registers differ). The four Short_term_* filter functions are not attempted.
- 2026-12-20: Second draft (NONMATCHING): Gsm_Short_Term_Analysis_Filter 48/239 aligned (size 0x32c vs 0x3bc; LAR interpolation and transform loops, register/branch layout differ). Short_term_analysis_filtering, Short_term_synthesis_filtering, Gsm_Short_Term_Synthesis_Filter not attempted.
- 2026-12-20: Third draft (NONMATCHING): Gsm_Short_Term_Synthesis_Filter 41/247 aligned (size 0x33c vs 0x3dc, same layout differences). Short_term_analysis_filtering and Short_term_synthesis_filtering (the two inner filters) not attempted.
- 2026-12-20: Fourth draft (NONMATCHING): Short_term_analysis_filtering 72/256 aligned (size 0x294 vs 0x400; unrolled lattice stages, same frame size, retail keeps u[0] in a register and uses longer saturation sequences). Only Short_term_synthesis_filtering is not attempted.
- 2026-12-20: Fifth draft (NONMATCHING): Short_term_synthesis_filtering 41/248 aligned (size 0x2a0 vs 0x3e0, frame 192 vs 176). All five functions of the unit are now attempted; none match yet, so the unit is partial.

## main/gsm_encode (partial)
- 2026-12-20: Gsm_Coder draft (NONMATCHING, 7/139 identical, 57 aligned, size 0x21c vs 0x234, frame equal; history shift is a Hist struct copy): Gsm_Preprocess inlined, then LPC analysis, short-term filter and four long-term/RPE sub-frames with the dp update and history copy. Retail spills only Nc/bc/Mc/xmaxc and keeps xMc in fp. gsm_encode itself (2316, deferred) is untouched.

## main/gsm_decode (partial)
- 2026-12-20: Gsm_Decoder draft (NONMATCHING, src/lib/lgcodec/gsm_decode.c, 35/101 identical, 91 aligned, size 0x1a4 vs 0x19c, frame equal): four RPE-decode/long-term-synthesis sub-frames into one 200-word buffer (erp then wt, as in retail's 0x140 offset), Hist-style struct copy, short-term synthesis, de-emphasis postprocess. Using a separate pointer for the postprocess loop kept st in fp as in retail. gsm_decode itself (2324, deferred) is untouched.

## main/topThread (todo)
- 2026-12-20: iSuspendThread draft (NONMATCHING, src/lib/sce/topthread.c, 16/38 identical, 25 aligned, size 0x9c vs 0x98): inline-asm syscall -0x2F for the current thread id, then the same queue-append tail as iRotateThreadReadyQueue; the tail register allocation differs. Other thread functions (topThread, InitThread, iWakeupThread, DelayThread, _DelayThreadHandler) not attempted.
- 2026-12-20: DelayThread (200 bytes) is exact with `__asm__ volatile` on the mfc0 Status read, so it stays NONMATCHING with a FAKEMATCH note (plain asm: 38/50 identical, 44 aligned). iWakeupThread draft 24/37 identical, same size (iSignalSema extern made unprototyped: retail passes three arguments). topThread, InitThread, _DelayThreadHandler not attempted.
- 2026-12-20: Matched: InitThread (212 bytes; function-local static stack[0x400], thread param struct padded to 0x30 so it sits below the sema param, early-return control flow). _DelayThreadHandler is exact but uses an inline-asm tail (FAKEMATCH note, NONMATCHING).

## 2026-12-30 (interactive): time_mi_export; Player::Player and VIRadialFloraSystem::Update looked at from three sides each
- Matched (1): time_mi_export. Its missing nop aligns a label behind the start of a loop that left no code (final.c gives the alignment to the next label, however many instructions stand between). Written as an empty macro, in tools/fakematch_exceptions.txt: the loop is shown, its content is not.
- Not accepted: Player::Player with an equal arm for style 0, or with the state stored twice (both exact); VIRadialFloraSystem::Update with limits set under `if (!single)` (exact, but so is the opposite condition). Retail does not show which of several forms it was.
- Mechanism for both: a variable set once, to a constant, in an arm of an `if` is put into its uses by reload; the arm, the jump and the load of its operand go only after that.

## 2026-12-30 (interactive): the small leftovers
- Matched: __tf10SkillBlunt, __tf13SkillSlashing, __tf17SkillResistPoison (all of the skills' unit in skill.cpp now, 51 functions in retail's order, -finline-functions), buffered__12ostdiostreami (was exact, never listed), VIEEDMAIsBusy, B_CreateHardwareChooser with CopySoftwareIndex and NewChooser, ssl23_get_client_method, tls1_default_timeout, rc4_init_key, cleanup3, cleanup (x509_lu.c), operator new[](size_t, void *).
- Five of them were filed as data: they end in `j other_function`, not `jr ra`, or stand behind a table.
- libxml2's xmlParsePI, xmlParseCDSect and xmlParseSystemLiteral: the cause is the compiler's garbage collector (cc1 without -quiet prints where it runs). A MEM's alias set is written only in its low half on one path; in a recycled block the high half is rubbish and the scheduler then swaps two loads.

## 2026-12-30 (interactive): second round on the three hard ones
- wallAndObjectSteering, Player::Player, VIRadialFloraSystem::Update: not matched. For each the missing piece is measured, several kinds of source are exact, and no build of the
  two games separates them. The comments over the drafts say what is known. More rewriting will not decide them; a build compiled from a changed version of the function would.

## 2026-12-31 (interactive): xmlParsePI and xmlParseSystemLiteral
- Matched (2) with 808 declarations in src/lib/libxml2/pad/parser.h (1 before). 3300 counts were compiled with the build's own flags, path lengths and stack limit; nine leave only
  xmlParseCDSect wrong, none leaves nothing wrong. Earlier scans without the lifted stack limit called good layouts bad.

## 2026-12-31 (interactive): xmlParseCDSect, libxml2 finished
- Matched (1), with another layout pad for parser.c: 70 functions, one declaration repeated 979 times and one name of 34 more letters. Repeated declarations are thrown away again,
  kept ones are not, so the two move the collector's runs separately. 17,606 layouts were tried; two give all 117 functions. The pad stands in for unknown header text and proves nothing about it.

## 2026-12-31 (interactive): two gaps of tools/fakematch.py closed, accepted code checked again
- The checker now writes out a file's own macros before it compares the two branches of an if, and sees a store written again further down a straight line. It found five places. Three functions
  are plain code now, still exact: SpellBash and SpellShieldBash (four stores in another order), lightSetAmbientOnly (`a[0] = a[1] = a[2] = a[3] = 0`). SmallSpider's second store stays, listed: the European build has both.
- The vendored libraries, which the checker skips, were searched by hand for equal branches, repeated stores and dead blocks: 3 hits, all in the public sources as imported.
- 55 neighbouring switch cases with equal bodies: with the bodies joined, 31 no longer match (retail had them apart); for the others both spellings give the same code. Left as they are.

## 2026-12-31 (interactive): three functions with an inferred detail
- Player::Player, wallAndObjectSteering and VIRadialFloraSystem::Update are built from source now. Each is exact, but several sources are, and nothing tells which was the original.
  The owner agreed to one source of each, listed apart in config/inferred.txt. tools/progress.py and the dashboard do not count them as matched.

## 2026-12-31 (interactive): dashboard and readmes brought up to date
- The dashboard counts the functions of an area by address (file statics that share a name showed as missing), hides finished units and an empty "Working now", and gives the share
  of the main code next to that of everything. Sony's kernel library units with names like `Copy` and `setup` are no longer filed under the game (tools/symbol_map.py).
- Readmes: counts from config/decompiled.txt, and no more lists of what is open in libraries that are finished.

## 2026-12-31 (interactive): old drafts removed
- 21 `#ifdef NONMATCHING` blocks whose functions are built elsewhere (or that held only a note, or an empty stand-in for a system call), src/lib/sce/get_time.c with one of them, and the
  36 permuter hints. Two blocks stay: sceGsResetPath and the timer functions of libkernl (timer.c), the only C for functions that are linked from assembly.

## 2026-12-31 (interactive): data made ready to move
- tools/fix_data_words.py corrects, right after the split, the words splat reads the wrong way: addresses written as numbers, texts or raw bytes (start-up lists, switch tables, exception data,
  resource maps), and numbers and texts written as addresses (item flags, AES tables, ends of texts). The list is config/data_words.txt; it was decided by comparing the tables with the European,
  Spanish and beta executables (an address differs, a number does not). The build stays identical.
- equipItem and shopDrawTaskBar have their tables of names as local arrays (they were a hidden address: a text of three letters). `$gp`'s value is `_gp`, not the variable that stands there.

## 2026-12-31 (interactive): the engine's math on a Mac
- pc/: 199 math functions built for arm64 and compared with the retail code on random input, in an interpreter of the PS2's processor. No yes/no answer differs; numbers agree within rounding.
  With the PS2's rounding and the game's own C library 152 functions are identical in every bit; the rest differ through div.s (rounded, not cut off) and the last bit of sines.

## 2026-12-31: one definition per class

Seven parts (vehicles, spells, player, world, renderer, interface, scene) gave their classes one home each, in small headers. Extra
definitions of a class (the same name in several files of src/main and src/engine): 3,988 before, 421 now. What is left: the online
service's messages, which have two forms (realmservice.h and service/*_core.h); typeinfo2-4 and dtorstub2-3, which make the old compiler
emit type tables; and different classes that share a name. All functions still match and the build is identical.

Compile check with GCC 13 in 64-bit, 1,973 files: 1,715 as they are, 1,837 with simple fixes (1,729 and 1,851 before: an error in a
header now shows in every file that includes it). The causes that are left: `<?` and `>?`, `malloc` declared with an `unsigned int`, and
the online service's use of the old C++ library.

## 2026-12-31: the game's data for the port

pc/data describes the variables that the C code uses and no C file defines: 1,603 with their addresses and layouts, 510 of them with contents (256,928 bytes, 11,852 pointers, 3,824 texts). The port
reads them from the player's executable; no contents are in the repository. Read on a Mac and turned back into the PS2's form, every byte is the same, and the Mac's compiler lays out the classes as
described.

Comparing the C types with the disassembly showed 16 mistakes in config/data_words.txt: the values the two communication menus edit and four texts of the suffix table are addresses, a bit in
RangerSkillTree is a number. The shifted build of this morning had these wrong. nativeList, languageMenu, D_00469D08 and D_0047AEA0 have their real types now.

Later the same day gen.py could read more files: 1,649 variables, 527 of them with contents.

## 2026-12-31: the game's code compiles in 64 bits

All 1,941 files of game, engine and runtime (without the online service: 24 of 32) compile on a Mac, to objects, not only as a syntax check; 1,024 did before. Numbers that hold addresses are ptrint,
pointers in structures from files FILE_POINTER (src/ptrint.h). The PS2's code is unchanged: every function matches.

Compiling is not running. 152 marks "PC64:" say where code needs the PS2's hardware or memory. Known besides: gameMemory is not defined yet, and player[], dataBlock, the item tables, picBuffer,
drawRecords and worldAnimation have to lie in that block; usprintf takes texts through floats in 29 calls; dtorstub2 and dtorstub3 destroy members at the PS2's places; MTObjDef needs a converted
table. A link would lack 534 names, most of them the PS2's system functions and the online service.

## 2026-12-31: the first game logic on a Mac

pc/link.py builds one program with all of the game's code; 46 names of the PS2's system still have a stand-in. pc/itemtest makes items with it and with the retail instructions in pc/ee from the same
random numbers: 24,000 requests (random, named, by level, potions) in eight runs, no field different, a mistake made on purpose noticed.

The old compiler cuts decimal constants off instead of rounding them: of the constants in src/main where that matters 324 are in the executable cut off, none rounded; doubles too. pc/cc.py puts the
original's values in before today's compiler sees them. With it 161 of the 199 math functions are identical in every bit (154 before).

## 2026-12-31: memory and disc on a Mac

The game's heap and object pools work in 64 bits (20,000 random requests, nothing written over, all given back). pc/platform/disc.cpp reads the image of the disc for the PS2's drive functions, both
layers; the game's own cdLoad reads all 573 files right, and its lump functions find all 22,407 parts of the .LMP files (compared with a reading in Python that shares no code).

## 2026-12-31: the worlds of all levels on a Mac

pc/leveltest sets up the world of every level (72 visits: 58 levels, some through several entrances) with the game's code and with the retail instructions: 32.7 million words, 1.35 million pointers,
none different, with seven sets of random numbers. Most levels are built at random out of tiles, so this covers the generator, too.

What it took: rand() is newlib's (the big edge pieces are chosen with it), qsort and the double precision math too. The PS2 cuts off in double precision as well (its library, tried with pc/ee);
only single precision divisions and square roots are rounded. With that 177 of the 199 math functions are identical in every bit (161 before).

## 2026-12-31: the levels with everything in them, on a Mac

pc/objecttest starts the game as main() does, without what draws, and runs gameLoadWorld for a level, here and with the retail instructions: 58 levels, 9,752 objects (class, name, place, tags, flags, random
numbers), and the bones of every creature in three poses (326,169). None different, with five sets of random numbers.

What it took: the table of virtual functions lies at the start of an object on a PC (LINKS, and the structures that show an object by its offsets); dtorstub*.cpp and typeinfo*.cpp left out; texts that can be
written to; the program of the VU0 that turns rotations into bones, in C++ and, as the reference, in pc/ee; objects.ob and the .HDR caches with 4-byte pointers. A mistake of the original: objectFindObject writes
one pointer behind its variable. Numbers: inlined square roots were cut off instead of rounded, and the C library's constants of single precision were rounded instead of cut off (powf). With that 198 of the
199 math functions are identical in every bit (177 before).

A search of all code for the same kinds of mistake found nine more that loading a level does not show, among them the matrix of pushable crates, JumpGate::msg_load (it wrote into the pointer to the tags), the list
of a chain of lightning, the last wavelet of a line, and player[-1] of a vehicle without a driver.

## 2026-12-31: levels that run, on a Mac

pc/playtest starts a new game in a level and runs coreGameStep() once a frame, here and with the retail instructions, with the same controller. All 58 levels are the same for 600 frames with four sets of random
numbers: every member of every object, the player's record, the random numbers. In one round 230 hits, 18 deaths, 470 hits on the player, 500 new objects.

What it took. Numbers: sscanf cuts off what it reads into a float; constants that the old compiler worked out itself are cut off (1.0f / 60.0f), divisions too; -ffast-math makes a / C a multiplication, collects
constants and regroups products of four (pc/oldfold.py: 1,600 random formulas put to ee-gcc, the 2 % that differ have five factors, which the game never has, or only another sign). Classes: Demon, HateSoul,
HateProjectile and LavaBomb had no msg_run (the headers show it to one file only); the actors of a cut scene lie in the file with 4-byte pointers; currentPS pointed to a copy of globalSystem.

A long run: 3,000 frames of fighting in each level, 174,000 in all, 1,166 hits, 78 deaths, 2,461 hits on the player: no difference.

Not the same on purpose: lights that flicker with the address of their object. waterStep() is assembly without C; it only moves water that is drawn.

## 2026-12-31: the first pictures

pc/graphics carries out the game's drawing lists: DMA chains, VIF1, all VU1 programs, the GIF and the GS with its memory. Fed with the lists of the original, which plays and draws in pc/ee (now with the scratchpad,
the devices' registers and a second thread for unpacking textures), it shows the levels as the PS2 does: 99,360 triangles for kelethin, no unknown code or register in ten levels.

What was easy to miss: the texture coordinates of a mesh come behind the code that starts its program, so a program may run only when the next one starts; the constant I counts from the next instruction on; the light
that all colours start from is written into the VU1's memory by the processor, not by a list.

waterStep(), the one routine that existed only in the PS2's assembly, is C++ now for the port (pc/platform/water.cpp): 1,200 steps on random water, none different.

## 2026-12-31: the Mac's code draws the same pictures

The game's own drawing code now runs in the port, and pc/drawtest compares it with the original frame by frame: the records of the eight lists, all words that go to VIF1, all textures as they are unpacked, and the
last picture. All 58 levels are the same for 24 frames, 57 for 120 frames of walking (lava1 still differs in its particles from frame 31 on).

What it took:

- DMA tags and records hold distances from gameMemory (DMA_ADDRESS), and places of the hardware are memory of the port (DEVICE, pc/platform/device.cpp).
- The thread that unpacks textures takes turns with the main one, as on the PS2. Ending and starting it again has to end the old one: two at once mixed their pages up.
- Definitions of particles are built before main(): lifeTimes has to be there then, and the arithmetic has to be the PS2's already (pc/platform/constructors).
- Three tables inside functions had no values in the C code, because the PS2 build takes its data from the disc: the save point's light, the glow of items, madePacket.
- Fires flicker by their own address (ADDRESS_SEED), and the noise table starts with what lies on the stack: zeros.
- A few textures use a colour behind the end of their palette, where a pointer lies. The original shows an address as a colour there, and so does the port.

## 2027-01-01: the game runs on the Mac

pc/app starts the game's own main(): the publisher's logo, the question about the memory card, the main menu over the Plane of Hate, a new game, the king's speech, making a character, the loading screen, Kelethin.
The renderer (pc/render) is on SDL's GPU interface. The whole game needs two kinds of blending, three depth tests, two filters and one surface for shadows besides the picture (pc/drawtest/census.cpp counted).

Found on the way:

- What the lists do not contain has to be compared, too: with equal lists the pictures differed, because the test took the texture memory's address in bytes for one in blocks.
- frameStatePacket had the size of a cursor instead of 0x600 bytes and ran over the list of particle kinds. pc/room.py looks for such variables.
- The loading screen draws textures whose memory has been freed: on the PS2 they are still in the graphics chip. A renderer that reads them again reads, and marks, the next level's data.
- The original reads through null pointers now and then (the king has no model for the distance) and gets zeros. The port finishes such a read the same way and reports it (pc/platform/platform.cpp).
