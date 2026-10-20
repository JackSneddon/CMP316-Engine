# Article I.    Engine Purpose

## Section 1.01                  Engine Niche

I would like to make this engine support multiple windows that share the same game world. Where objects that belong to one window are parented to it, and as that window moves so does its objects. Where windows overlap, so do their objects; any window can render the objects of any other window when they overlap.

## Section 1.02                  Engine Genre

The engine will be designed/developed with the purpose of creating 2D games with room-based levels. For the purpose of this document a “Room” is a collection of static and dynamic objects that comprise a distinct playable area within a game that is diegetically connected ≥1 other distinct playable areas in the game world, i.e. in a metroidvania. Each window (See 1.01) will be its own room, the engine will have a tool to build rooms with.

## Section 1.03                  Notes on my words

I was not the most consistent in writing this document since I kept revising it with new ideas. When I say object or entity I mean the same thing, an thing in the game world that has some behaviours. When I say behaviour or component I mean the same thing, some data with logic that belongs to an object. Blue highlight is a note to self, yellow highlight is a thought, red highlight is a note to expand on something

## Section 1.04                  Acknowledgement

I do realise that there is a better way to implement the style of game this engine is intended to create. Instead of having multiple windows, a single borderless transparent window could cover the whole screen and draw fake windows as just rects with other objects parented to them. However that’s the kind of thing you implement as a user of the engine. if I do that then the engine stops being directed and special and  this is the only idea I came up with that wasn’t a poor unity clone. If **_YOU_** have an idea on how to keep it interesting with the simpler better method please tell me.

# Article II. Engine Components

## Section 2.01                  Libraries

Every external library that has a competing alternative (physics, rendering, GUI, input, audio) is wrapped in an engine owned interface. Swapping a library would mean writing a new wrapper and changing which implementation is used, so swapping a library won’t bubble up syntax changes to other engine areas. Wrapping also allows the engine to use its own syntax not beholden to the library of choice.

### (a)    Exceptions

An exemption from this rule would be libraries that do the same job in wildly different ways, like object management. E.g. If ENTT was used for game object management there would be no wrapper, as ECS and an object oriented approach cannot share a meaningful united interface.

### (b)    Guidelines

1.      Wrap at the engine-component level (IPhysicsWorld, IRenderDevice), not mirroring the API of the library 1:1. A 1:1 mirror allows the libraries design language to sneak its way into the engine.

2.      Wrapper interfaces should not expose library types. Engine owned types for math, handles, and enums will be used and converted inside the wrapper. (These types themselves can be derived from a library, but it must be one library to rule them all (GLM????))

3.      Wrapper selection will be done at compile time because it is simpler and more efficient (I presume) than a runtime selection approach.

4.      A dedicated folder for third-party libraries will be kept along with a short record per-library (version, license, which wrapper owns it) to keep things tidy.

## Section 2.02                  Platform

The platform layer will use the same interface/wrapper approach as section 2.01. Only a windows implementation is planned, the aim is to isolate the parts of the Win32 API that are needed behind a cleaner engine interface. Really because I just don’t like the Win32 conventions and want to use them as little as possible.  
Note: I am considering using SDL3, if I do then the “Platform” becomes defunct and won’t be implemented.

### (a)    IPlatform responsibilities

·         Window creation, destruction, and maintenance (changing properties like title, size, fullscreen, position, etc)

·         Translate the native event pump into engine events

·         File system access

·         Timer (for delta time, fixed timestep)

·         Threads, mutexes and atomics (maybe? I am not committing to this though)
### (b)    Windows

Program windows are owned by the platform - there will not be a separate window manager. The renderer will be able to receive the native handle to create its swapchains (1 per window), but the platform won’t own the swapchains and the renderer won’t own the windows.

## Section 2.03                  Application

The application is the part the user gets to control and implement. The application is loaded by the engine before any window or device context exists, so that it can configure the engine. The engine will provide a base Application singleton class.

### (a)    Application Base

The application derived class made by the user will have the most minimal functionality. The user will override the following pure virtual functions:

·         GetConfig() – returns a struct used for engine configuration.

·         OnTick() -  What to do on a standard game tick.

·         OnPhysicsTick() – What to do on a standard physics tick.

·         OnRender() – What to do at the end of a frame.

·         OnDrawUI() – What to do when UI is drawn.

·         StartApp() – What to do when the app starts, called by engine

·         CloseApp() – What to do before the app closes, called from anywhere

·         ScheduleSceneChange() – Since the app is a singleton, allows any game object to request a scene change. This might change and mean something else when I finalise the room idea.

~~The base class will implement a **final** Run() function that schedules running the app-defined functions in the correct order as well as updating the Renderer and Physics system (2.04 and 2.09 respectively) both of which are owned by the engine but accessible to the app.~~
The update loop is managed by the Core (The owner of the application), so is the updating of the renderer and physics system. The Application will maintain access to both.

### (b)    Lifecycle

1.      Entrypoint directs to the engine.

2.      Engine starts and initialises logging and platform.

3.      Engine instantiates an application ptr using an extern (So the engine never needs to know the application)

4.      Engine calls the configure function on the application to get back a generic configuration struct.

5.      Engine creates window and device contexts using the config.

6.      Engine initialises remaining engine components then calls an init function on the application. At this point the application will request its first scene through the interface ( See 2.06)

7.      The engine begins running the application.

8.      On quit (CloseApp()), the engine breaks down in reverse order of start up.

## Section 2.04                  Rendering

The goal is for multiple renderers to be able to run in parallel. E.g. a static renderer, a dynamic renderer, and a skinned mesh renderer (THESE ARE EXAMPLES, NOT PROMISES). Static objects defined in a scene file are laid out nicely for instancing (static renderer) and never change. Objects added after load would use the dynamic renderer (not be instanced).

### (a)    Structure

·         An IRenderDevice interface would wrap the graphics API (buffers, pipelines, textures, commands)

·         An IRenderer interface is implemented per-renderer strategy (outlined above). With methods  for preparing (culling, buffer updates), drawing, scene loading/unloading, probably more I haven’t though of yet

·         A Render Context with per frame data like cameras, render targets, frame index, and light data

·         A Renderer Registry with an ordered list of the renderers that are active. Order matters (like opaque before transparent)

·         **Static Renderer:** on scene load will gather all static objects, sort them by mesh and material, build one instance buffer and then never change.

·         **Dynamic Renderer:** will store a pool of renderables and upload any dirty instance data every frame. No instancing.

·         **Skinned Renderer:** please don’t make me think about that ☹

### (b)    Flow

A scenes OnRender() function is called at the end of the frame (2.06). The scene will get all its renderable component pools and hand them to the appropriate renderers. The renderers will then sort and cull and do renderer things. The scene doesn’t draw anything itself.
####                   (i)     Frontend Flow
A frontend renderer will have the overview of the render flow and be responsible for deciding what is happening and when. It's given or gathers all renderable objects, sets GPU state, uploads buffers, all without implementing any of the logic, working purely with render commands.
Commands will generally run in the order:  BeginFrame(), SetRenderTarget(), ClearFrames(), DrawCalls, CopyToRTV() for each swapchain, EndFrame(), 

## Section 2.05                  Game Object/Entity Management

I will use an ECS kind of architecture. I would like to implement a custom entity behaviour system using pools, where objects hold handles to their components and to other objects; only the scene would know true ptrs (so it can rearrange them).

### (a)    Handles

Every allocator that returns handles to data will keep a dictionary (or similar) that stores the handle-data relation. This allows memory managers to move and shift data around and just update where a handle points to, instead of updating everywhere that a ptr is held.

### (b)    Pools

Each component type will have its own pool managed by the scene (2.06). This is because it allows cache friendly iteration _and_ makes defragmentation and relocation of memory simpler (when combined with handles). Destruction of a pool member will be deferred to the end of a frame so iteration isn’t interrupted. I’ll implement pools the way they are described in Game Engine Architecture (5.2.1.2)

### (c)    Behaviour Callbacks

Not every behaviour will use every scene call (2.06B). Which behaviour pools use which callbacks will be stored for efficiency reasons, probably using a bit mask. The same will apply for lifecycle callbacks (OnCreate, OnEnable, OnDisable, OnDestroy, etc)

## Section 2.06                  Scene Management

A scene is comprised of many rooms (1.02) and is in charge of keeping track of those rooms and their objects. The engine will expose a scene management interface to the Application (2.03) so that the application is in charge of what rooms to load and when to load them. The interface also allows the application to be in charge of how/when the scene as a whole is updated (though 2.03A has a default for this). However, the engine is in charge of managing the loading from disk (for rooms), the allocation of space (for scenes), and holding/providing access to scenes.

### (a)    Loading Scenes

A scene is just a collection of rooms and a nice way to store them. Once rooms are made in the editor (3.01) they can be specified in a scene file. A scene file is just a list of rooms to load and where to position them on screen. These scene files will also be created through the editor.

### (b)    Scene Architecture

A scene will be a class that contains 6 functions:  
1. OnLoad() – will be called when the scene is loaded from disk.  
2. OnStart() – will be called when the scene is set to the active scene.  
3. OnTick() – called every frame, variable timestep.  
4. OnPhysicsTick() – called every fixed timestep, in time with the physics system.  
5. OnRender() – called at the end of each frame, renders all objects  
6. OnDrawUI() - called before UI is drawn properly, lets entities make UI draw calls.
7. OnExit() – called when the scene is exited (opposite of OnStart()).  
8. GetPool`<T>`() – returns the pool for the given behaviour  
9. Find(Handle) – returns the object/behaviour that owns the handle  
10. Spawn(Handle) – creates a copy of object that owns the handle and returns a new handle  
11. Destroy(Handle) – deferred to end of frame, destroys the object/behaviour  
  
A scene itself does not handle the physics or rendering systems, the related functions are for calling the correlated functions on game objects.  
  
E.g. when OnPhysicsTick() is called, all gameobjects that implement OnPhysicsTick() have that called. Like on object applying a force to a rigidbody before the physics system updates.  
  

### (c)    Scene Interface

The engine will handle the loading, storage, and access of all scenes. The application will never handle a scene directly, only through the scene interface.

####                   (i)     Loading and Memory Management

When a scene is loaded, all its rooms are loaded. A room has 2 parts, the static objects that are children of the room and the dynamic objects that happen to begin life in the room. For each room the scene will hold: all the static game objects that belong to the room, a game object (and transform) that represents that room, the window handle for the room. When a room is loaded all its objects and their behaviours are create in their respective pools and their handles are recorded, when a room is unloaded these handles are iterated over and their related data is removed. This is with the exception of dynamic objects, which are not tracked and instead just exist in the scene.

####                 (ii)     Updating a Scene

Through the scene interface the application will call the functions outlined in 2.06B to update the scene. When these functions are called the scene will call the same functions on all behaviours that implement those functions.

####               (iii)     Switching Scenes

The application requests the scene interface to change. This is deferred to the end of the frame. The old scene will have onExit() called, it will then be unloaded and all its memory freed, then the new scene is created and OnStart() called.

## Section 2.07                  Resource Management

Resources are textures, models, sounds, shaders, scenes, rooms. One central place for all resources is quite useful. The resource manager will be available to the application.

### (a)    Asset IDs

An asset ID is a stable identifier per asset. An asset ID will be a hash of the asset name and resource type.

### (b)    Handles

An asset ID (above) will be the handle for a particular resource. Since the asset ID (and therefore handle) is made from a string name and resource type, a register of handle-to-name can be kept so users don’t _need_ to keep their handles and can just remember the string name. Strings are inefficient but I won’t do comparison on them and will try to limit their use to places where move semantics and Rvalues can be employed.

### (c)    Registries

One registry will be kept per resource type, linking handle/ID to its asset. A registry is created for a certain resource type once its loader has been registered (see next).

### (d)    Loading

Asset loading will be implemented through interfaces. There should be one IAssetLoader per resource type that gets registered with the resource manager. This decouples the manager from loading resources and lets the user define their own loaders if they have custom types. The default resources used by the engine will have loaders implemented.

### (e)    Asset Pipeline

I know most source formats aren’t immediately usable in engine. Any source format should be converted to an engine ready format using a build tool. These engine ready formats are what the loaders should use.

## Section 2.08                  User Input

Generally I’ll just wrap SDLs input in a nice input class with layers.

### (a)    Layers

Layers give the user access to multiple ways to interpret input.

####                   (i)     Raw

The first layer is the raw device state. Whatever can just be grabbed from SDL.

####                 (ii)     States

The second layer is per frame states. Like pressed, held, released, and mouse delta.

####               (iii)     Action Mapping

The third layer is action mapping. The input system can be requested to make a new action, then behaviours can subscribe/unsubscribe functions to these actions. An action has a name and an input-based lambda query to fire.

## Section 2.09                  Physics

Physics should follow Unitys model (its just what I’m used to) where colliders and rigidbodies are components. Global physics functions through the physics interface will handle queries (shapecasts, raycasts, and similar). Each rigidbody exposes its own functions for applying forces and such.

### (a)    Interface (IPhysicsWorld)

·         Bodies – are created & destroyed from Rigidbody and Collider components (using the components lifecycle callbacks)

·         Colliders – Box, Sphere, Capsule, Convex shape

·         Rigidbody – AddForce, AddImpulse, AddTorque, set & get velocity, mass, drag, gravity

·         Queries – Raycast, Spherecast, Shapecast, OverlapSphere/Box

·         Collision layers and a layer-collision matrix (maybe, if I can do that in a way the user defines)

·         Events – functions can be subscribed to a rigidbody’s OnEnter/Stay/Exit collision/trigger events.

·         Step – gets called by the main loop after all OnPhysicsTick calls. After stepping, all physics transforms are copied back to game objects. (Need to tackle how this would work with physics objects and colliders inside windows that get moved)

## Section 2.10                  Object/Scene Serialisation

I have no idea how I’m going to do this yet. I know I want rooms to be individual files and scenes to be individual files that just specify which rooms to spawn and where. Room files will probably just start with the size of the window then break out each object into its components and the component values to fill.

## Section 2.11                  Core

The engine core owns everything. It owns the application, the platform, the service locator and all the services/subsystems. The entrypoint creates a core and gives it the application.

### (a)   Ownership
The core is the root of the engine. It is created at the entrypoint and given the application, then makes/owns everything else. 


# Article III.                       Tools

## Section 3.01                  Editor

## Section 3.02                  Runtime inspector