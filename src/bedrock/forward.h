// Copyright (c) 2024, The Endstone Project. (https://endstone.dev) All Rights Reserved.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#pragma once

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>

namespace endstone {
class CommandSender;
class Dimension;
class Level;
template <class T>
class NotNull;

namespace core {
class EndstoneLevel;
class EndstonePacketHandler;
class EndstonePlayer;
class EndstoneServer;
class EndstoneServerNetworkEventHandler;
}  // namespace core
}  // namespace endstone

using AttributeMessageType = int64_t;

// Classes
class _TickPtr;  // NOLINT
struct AbilitiesComponent;
class ActionQueue {};
class Actor;
class ActorAnimationControllerGroup;
class ActorAnimationGroup;
struct ActorBlockSyncMessage;
struct ActorChunkTransferEntry;
struct ActorDataDirtyFlagsComponent;
class ActorDefinition;
class ActorDefinitionDescriptor {};
class ActorDefinitionDiffList {};
class ActorDefinitionGroup;
class ActorDimensionTransferManager;
class ActorEventBroadcaster;
struct ActorFactoryArguments {};
class ActorFetcher;
class ActorInfoRegistry;
struct ActorHeadRotationComponent;
struct ActorLink;
struct ActorRotationComponent;
class ActorRuntimeIDManager;
class ActorSpawnRuleGroup;
class ActorTickNeededComponent;
struct ActorUniqueIDComponent;
struct ActorUnloadedChunkTransferEntry;
class AllowList;
class AnimationComponent;
class AppConfigs;
class AppPlatform;
class ArmorTrimUnloader;
class AsyncJoinTaskManager {};
struct AttributesComponent;
struct AutoCompleteInformation;
class AutomationBehaviorTreeGroup;
class BackgroundTaskBase;
class BackgroundWorker;
class BaseLightTextureImageBuilder;
class BasicTimer {};
class BehaviorFactory;
class Biome;
class BiomeComponentFactory;
class BiomeDefinitionListPacket;
struct BiomeJsonDocumentGlueResolvedBiomeData;
class BiomeManager;
class BlendingDataProvider;
struct BlockAnimateTickData;
class BlockDefinitionGroup;
class BlockEnvironmentAttributeNotificationComponent;
class BlockEventDispatcher;
struct BlockGraphicsModeChangeContext;
class BlockItem;
class BlockReducer;
class BlockSource;
class BlockTickingQueue;
class BodyControl;
class BossEventSubscriptionManager;
class BoundingBox;
struct Bounds;
struct BreakingItemParticleData;
class CameraPresets;
class CameraRegistry;
class CDNConfig;
class ChalkboardBlockActor;
class ChangeDimensionPacket;
class ChangeDimensionRequest;
class ChestBlockActor;
struct ChunkGenContext;
class ChunkGenerationManager;
class ChunkKey;
class ChunkSource;
class ChunkTickOffsetManager;
class ChunkTickRangeManager;
class ChunkViewSource;
class ClassroomModeNetworkHandler;
struct ClientBlobCacheStats;
class ClientLevel;
class ClientNetworkSystem;
class ComplexInventoryTransaction;
class ContainerBlockActorComponent {};
class ContainerManagerModel;
class ContainerModel;
class ContentCatalogPackSource;
struct CopperBehavior;
class CraftingContainer;
class CraftingContext;
class DataLoadHelper;
struct DeathTickingComponent;
class DespawnComponent;
class Dimension;
class DimensionBrightnessRamp;
class DimensionConversionData;
class DisplayActorManager;
class DynamicContainerTracker;
class DynamicPropertiesBlockActorComponent {};
class EditorAllowList;
struct EducationLevelSettings;
class EducationSettingsManager;
class EduSystems;
class EntityContext;
class EntityRegistry;
class EntityStorageBlockActorComponent {};
class EntitySystems;
class Experiments;
class FeatureRegistry;
class FeatureTypeFactory;
class FileArchiver;
struct FogDefinition;
class FrameUpdateContextBase;
class GameEventDispatcher {};
class GameMode;
class GameModuleServer;
class GameplayUserManager;
class GameSpecificNetEventCallback;
class GameTestLevelListener {};
class GameTestNetworkAdapter;
class GetCollisionShapeInterface;
class HitResultWrapper;
class HudContainerManagerModel;
struct HurtParameters;
class I18n;
class I18nObserver;
class IAddActorEntityProxy;
class IClientDimensionExtensions {};
class IContainerRegistryAccess;
class IContainerRegistryTracker;
class IContentTierManager;
class IDynamicContainerSerialization;
class IEduSystems;
class IEntityInitializer;
class IFileAccess;
class IFoodItemComponent;
class IGameModuleShared;
class IInPackagePacks;
class ILevelChunkEventManagerProxy {};
class ILevelCrashDumpManager;
class ILevelRandom;
class ILevelStorageManagerConnector;
class IMinecraftEventing;
struct INpcDialogueData;
class InternalComponentRegistry;
class InvalidPacks {};
class IOptionsReader;
struct IServerNetworkController;
class IServerNetworkHandlerImpl;
class IServerProduct;
class ISparseContainerSetListener;
class ISubChunkLighter {};
class ItemComponent;
struct ItemData;
struct ItemIconInfo;
class ItemStackNetManagerBase;
class ItemStackRequestData {};
class ITickingSystem;
class IUnknownBlockTypeRegistry;
class IWorldRegistriesProvider;
class JigsawStructureRegistry;
class KeyManager;
struct LegacyEventItemComponentData;
class Level;
class LevelBlockDestroyer;
class LevelChunk;
class LevelChunkBiomes;
class LevelChunkBuilderData;
struct LevelChunkFinalDeleter;
class LevelChunkMetaData;
class LevelChunkMetaDataDictionary;
class LevelChunkMetaDataManager;
class LevelChunkPerformanceTelemetry;
class LevelChunkVolumeData;
class LevelDataLease;
class LevelEventManager;
class LevelSoundManager;
class LevelStorageObserver;
class LevelStorageWriteBatch;
class LinkedAssetValidator {};
class LocalConnector;
class LootTables;
class Matrix;
struct MessToken;
class MinecraftGameTest {};
class MinecraftServiceKeyManager;
struct MobAnimationComponent;
class MobEffectInstance;
struct MobEffectsComponent;
struct MobHurtTimeComponent;
struct MobWalkAnimationComponent;
class MolangPackSettingsCache;
class MolangVariable {};
struct MoveInputComponent;
class NavigationComponent;
class NetworkChunkPublisher;
class NetworkSessionOwner;
class OfflineMusicPackManager;
class OnHitSubcomponent;
class OptionRegistry;
struct PackedItemUseLegacyInventoryTransaction {};
class PacketSender;
class PackManifestFactory;
class PackMetadata;
class Particle;
class Path;
class PauseManager;
class PermissionsFile;
class PhotoManager;
class PhotoStorage;
class Player;
class PlayerAbilitiesManager;
struct PlayerActionComponent;
struct PlayerContainerRefresher;
struct PlayerDestroyProgressCacheComponent;
class PlayerLimboActorManager;
class PlayerListener;
class PlayerListEntry;
class PlayerListManager;
class PlayerListPacket;
class PlayerLocationReceiver;
class PlayerLocationSender;
struct PlayerMovementSettings;
class PlayerMovementSettingsManager;
class PlayerPermissionsManagerImpl;
class PlayerPermissionsSynchroniser;
class PlayerSleepManager;
struct PlayerSleepStatus;
struct PlaySoundOptions;
class PortalForcer;
class PostprocessingManager;
class PrivateKeyManager;
class ProjectileComponent;
class ProjectileFactory;
class PropertyGroupManager;
class RandomizableContainerBlockActorComponent {};
class RenderParams;
class RepositoryPacks;
struct ResolvedItemIconInfo;
class ResolvedTextObject;
class ResourceLoadManager;
class ResourcePackFileUploadManager;
class ResourcePackListener;
class ResourcePackManager;
class ResourcePackRepositoryRefreshQueue {};
class RopeSystem;
class RuntimeLightingManager;
class SavedDataStorage;
class Scheduler;
class ScreenSetupCleanupHelper;
struct ScreenshotOptions;
class ScriptDeferredFlushTracker;
class ScriptPackSettingsCache;
class SearchQuery;
class Seasons {};
struct SendPacketsComponent;
class ServerAudioContentRegistrationHandler;
class ServerConnectionAuthValidator;
class ServerInstanceEventHandler {};
class ServerLevel;
class ServerLocator;
class ServerMetrics;
struct ServerNetworkHandlerDependencies;
class ServerNetworkSystem;
class ServerPackSettingsFactory;
class ServerParticleManager;
class ServerPlayer;
struct ServerPlayerBroadcastMoveSystem;
struct ServerPlayerCurrentMovementComponent;
class ServerPlayerSleepManager;
struct Shareable;
struct SnapshotFilenameAndLength;
struct SoundEventIdentifier;
class SoundPlayerInterface;
class SpawnConditions;
class SpawnGroupRegistry;
struct SpawnSettings;
class StrictEntityContext;
class StructureManager;
class StructureSpawnRegistry;
class SubChunkBrightnessStorage;
class SubChunkInterlocker;
class SubChunkManager;
class SubChunkPacket;
class SubChunkPos;
class SubChunkRequestManager;
class SubpackInfoCollection;
class SurfaceBuilderRegistry;
struct SyncedClientOptionsComponent;
class TagCacheManager;
class TaskGroup;
class TempEPtrManager;
class TextFilteringProcessor;
class TickDeltaTimeManager;
class TickingAreaList;
class TickingAreasManager;
class TickTimeManager;
class TintMapColor;
class TradeTables;
class TrimMaterialRegistry;
class TrimPatternRegistry;
class TrustedSkinHelper;
class WeakEntityRef;
class WorkerPool;
class WorldClockRegistry;
class WorldGenerator;
class WorldHistoryPackSource;
struct WorldSaveAndExitPackTelemetryData {};
class WorldSessionEndPoint {};

// Enums
enum class ActorEvent : std::uint8_t;
enum class ActorResetRule : std::uint8_t;
enum class ArmorMaterialType;
enum class BehaviorStatus;
enum class BlockActorRendererId : std::uint8_t;
enum class BlockDestroySound : std::uint8_t;
enum BlockRenderLayer : std::uint8_t;
enum class BlockSupportType;
enum class ChunkCachedDataState : std::uint8_t;
enum class ChunkDebugDisplaySavedState : std::uint8_t;
enum class ChunkTerrainDataState : std::uint8_t;
enum class ClientPlayMode : uint32_t;
enum class CommandOriginSystem;
enum class CompactionStatus;
enum class DeviceMemoryTier : int;
enum class FertilizerType : std::uint8_t;
enum class InHandUpdateType : std::int8_t;
enum class ItemColor : std::uint8_t;
enum class ItemTransformType : unsigned int;
enum class LevelChunkFormat : char;
enum class NewInteractionModel : int;
enum class PlatformType : int;
enum class PotionType : int;
enum class RedstoneLogicExecutionFlags : std::uint8_t;
enum class ShowStoreOfferRedirectType : unsigned char;

// Nested Classes and Namespaces
namespace BlockSourceVisitor {
struct CollisionShape;
}
namespace PositionTrackingDB {
class PositionTrackingDBClient;
class PositionTrackingDBServer;
}  // namespace PositionTrackingDB
namespace Automation {
class AutomationClient;
}
namespace Bedrock {
class ActivationArguments;
class WorkerPoolHandleInterface;
namespace LevelDb {
class ProfilingStatistics;
}
}  // namespace Bedrock
namespace br::worldgen {
struct SpawnerData;
class StructureSetRegistry;
}  // namespace br::worldgen
namespace cereal {
struct ReflectionCtx;
}
namespace cg {
class ImageBuffer;
}
namespace Core {
class FileHandlePool;
class FileImpl;
class FilePathManager;
class FileStorageArea;
class FileSystem;
class FileSystemImpl;
struct LevelStorageResult;
class Random;
class StorageAreaState;
}  // namespace Core
namespace ClientBlobCache {
namespace Server {
class ActiveTransfer;
class ActiveTransfersManager;
class Blob {};
class TransferBuilder;
}  // namespace Server
}  // namespace ClientBlobCache
namespace SpawnCategory {
enum Type : int32_t;
}
namespace EAS {
class EASManager;
class IEnvironmentAttribute {};
}  // namespace EAS
namespace Editor {
class IEditorManager {};
class IEditorPlayer;
}  // namespace Editor
namespace mce {
class UUID;
}  // namespace mce
namespace NetherNet {
class IIdentityAssertionGenerator;
class ISocketFactory;
}  // namespace NetherNet
namespace ServerConfiguration {
struct ServerConfigurationJoinInfo;
}  // namespace ServerConfiguration
namespace Social {
class GameConnectionInfo;
enum class GamePublishSetting;
struct Nonce;
struct ResolvedExperienceInfo;
}  // namespace Social
namespace Social::Events {
struct ServerTelemetryData;
}  // namespace Social::Events
namespace Scripting {
class LifetimeRegistryReference;
class RegistryManager {};
template <typename T>
struct TypedObjectHandle;
}  // namespace Scripting
namespace ScriptModuleMinecraft {
class CustomCommandRegistry;
class IScriptItemCustomComponentRegistry;
class IScriptWorldBeforeEvents;
class ScriptBlockComponentRegistry;
class ScriptBlockCustomComponentsRegistry;
class ScriptCustomDimensionRegistry;
class ScriptCustomSpawnRulesRegistry;
class ScriptItemComponentRegistry;
class ScriptPropertyRegistry;
}  // namespace ScriptModuleMinecraft
namespace ResourcePackPathLifetimeHelpers {
class ResourcePackPathCache {};
}  // namespace ResourcePackPathLifetimeHelpers
namespace VoxelShapes {
class VoxelShapeRegistry;
}

namespace br::spawn {
class EntityTypeCache;
class SpawnPlacements;
struct State;
}  // namespace br::spawn

namespace MovementDataExtractionUtility {
class SnapshotAccessor;
}
namespace SharedTypes {
enum class ItemCooldownType : unsigned char;
}
namespace SharedTypes::Legacy {
enum class EquipmentSlot : int;
}
namespace SharedTypes::v1_26_20 {
enum class NoteBlockInstrument : std::uint8_t;
}
namespace SharedTypes::v1_26_50 {
struct CameraPreset;
struct ProjectileOnHitSubcomponent;
}  // namespace SharedTypes::v1_26_50
namespace SharedTypes::v1_26_70 {
struct ItemDocument;
}
namespace SharedTypes::Comprehensive {
using CameraPreset = v1_26_50::CameraPreset;
using ItemDocument = v1_26_70::ItemDocument;
using NoteBlockInstrument = v1_26_20::NoteBlockInstrument;
using ProjectileOnHitSubcomponent = v1_26_50::ProjectileOnHitSubcomponent;
}  // namespace SharedTypes::Comprehensive

class PacketGroupDefinition {
public:
    struct PacketGroupBuilder;
};

// Template Classes
template <typename... Components>
class EntityModifier;
template <typename Type, typename... Args>
class Factory;
template <typename T>
class LevelChunkGridAreaElement;
template <typename Component>
class Optional;
template <typename Type, typename... Args>
class OwnerPtrFactory;
template <typename T>
class ServiceReference;

// Aliases
using EquipmentSlot = SharedTypes::Legacy::EquipmentSlot;
using ItemCooldownType = SharedTypes::ItemCooldownType;
using ItemIconInfoFactory = std::optional<ItemIconInfo> (*)(const std::string &, int);
using PlayerListEntries = std::unordered_map<mce::UUID, PlayerListEntry>;
using TrackedUniqueChunkPtr = std::unique_ptr<LevelChunk, LevelChunkFinalDeleter>;
