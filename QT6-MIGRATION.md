# Qt 6 migration

Migrate the Polish and English tutorial section by section on the `qt6` branch. Use the Qt 6.8 documentation as a reference baseline. Record the Qt versions and platforms used to build and run each example.

Each checkbox is one task. Keep API identifiers unchanged in both languages. For a LearnOpenGL topic, explain the same graphics concept using Qt, provide an exercise with an expected result, and build and verify it before marking the lesson complete. Record separate results for framebuffer tests and visible-window tests.

## LearnOpenGL with Qt 6

- [x] [Creating a window and Hello Window](docs/en.html#qt6-learning-path): configure a Qt OpenGL surface and context, initialize access to OpenGL functions, and let Qt deliver paint events.
- [x] [Hello Triangle](docs/en.html#_tutorial_01_opengl_innerhalb_eines_qwindow): upload and describe vertex data, use the shader program, and draw a frame. Windows, Qt 6.12.0 and MinGW. The framebuffer showed the expected triangle and background colors.
- [x] [Shaders](docs/en.html#qt6-shader-exercise): edit the fragment shader, set a uniform from Qt, and interpolate a vertex output. Built and verified all three changes using pixel checks on the same Windows kit.
- [x] [Hello Triangle: indexed drawing](docs/en.html#_element_indexpuffer): the four-vertex EBO and six-vertex versions of Tutorial 02 rendered identical 512 × 512 images on Windows.
- [x] [Textures](docs/en.html#qt6-textures): build the sampler and texture-coordinate exercise with `QOpenGLTexture`. Exact pixel checks passed for both UV orientations. A separate run verified the effect of linear filtering.
- [x] [Transformations and coordinate systems](docs/en.html#qt6-transforms): pass the model, view and projection matrices to GLSL. Windows framebuffer tests checked translation, rotation, depth testing and clipping against the near plane.
- [x] [Basic Lighting](docs/en.html#qt6-basic-lighting): render ambient, diffuse, specular and their sum. The example compiled and its four-mode framebuffer self-test passed with Qt 6.12.0 and MinGW on Windows.
- [x] [Embed OpenGL in a Qt Widgets window](docs/en.html#_tutorial_04_verwendung_des_qopenglwidget): a hidden `QOpenGLWidget` returned the expected gradient and updated its framebuffer when the two button signals were triggered.
- [x] [Orbital Courier](docs/en.html#qt6-orbital-courier): build the original capstone using Qt Widgets, a Phong shader, two cameras and an independent movement and collision simulation. The Qt 6.12.0/MinGW self-test checked synthetic key events, game states and three real OpenGL frames.
- [x] [Package the Windows build](docs/en.html#qt6-courier-package): `windeployqt` assembled the capstone package, and its self-test passed with Qt and MinGW removed from `PATH` on the build computer.
- [ ] Check the visible windows, frame presentation and physical keyboard controls on the Windows desktop. Repeat the project and packaging checks on a second PC.
- [x] [Camera](docs/en.html#qt6-courier-camera-code): compare an overview and a player-follow camera, and use Qt events to switch between them. The follow view was verified in the capstone framebuffer test.
- [x] [Colors](docs/en.html#qt6-colors): compare object and light RGB colors with a separate light marker. Windows Qt 6.12/MinGW framebuffer checks passed for three light colors; visible controls remain unverified.
- [ ] [Materials](https://learnopengl.com/Lighting/Materials): expose strengths and shininess as material properties.
- [ ] [Lighting maps](https://learnopengl.com/Lighting/Lighting-maps): add diffuse and specular maps with Qt textures.
- [ ] [Light casters](https://learnopengl.com/Lighting/Light-casters): verify directional, point and spot lights.
- [ ] [Multiple lights](https://learnopengl.com/Lighting/Multiple-lights): combine lights in the Qt example.

Main topics was checked against the Qt 6.8 reference. This documentation change did not require a build.

Supported platforms and OpenGL version was checked against the Qt 6.8 reference, Apple documentation and the example sources. No build or runtime checks were run for this section.

## Introduction
- [x] [Chapter opening](docs/en.html#_einf%C3%BChrung)
- [x] [Main topics](docs/en.html#_kernthemen)
- [x] [Supported platforms and OpenGL version](docs/en.html#_plattformunterst%C3%BCtzung_und_opengl_version)
- [x] [Getting started](docs/en.html#_grundlagen): reviewed learning resources, corrected the GLFW/GLEW description and linked the Qt 6.8 documentation in EN and PL.

## 1. Tutorial 01: OpenGL in a QWindow
- [x] [Chapter opening](docs/en.html#_tutorial_01_opengl_innerhalb_eines_qwindow)
  Tutorial 01 opening (EN and PL): built the qmake project with Qt 6.12.0 and MinGW on Windows. An offscreen framebuffer check with the example’s rendering code verified OpenGL 3.3 core and sampled the expected triangle and background colors.
- [x] [1.1. A closer look at QWindow](docs/en.html#_qwidget_n%C3%A4her_betrachtet): checked surface selection, context setup and event handling against the Qt 6.8 reference and Tutorial 01 source.
- [ ] [1.2. A common base class for OpenGL rendering windows](docs/en.html#_allgemeing%C3%BCltige_basisklasse_f%C3%BCr_opengl_render_fenster)
- [ ] [1.2.1. Initializing the OpenGL window](docs/en.html#_initialisierung_des_opengl_fensters)
- [ ] [1.3. Implementing a concrete rendering window](docs/en.html#_implementierung_eines_konkreten_renderfensters)
- [ ] [1.3.1. Shader programs](docs/en.html#_shaderprogramme)
- [ ] [Compiling and linking shader programs](docs/en.html#_compilieren_und_linken_von_shaderprogrammen)
- [ ] [1.3.2. Vertex buffer objects (VBOs) and vertex array objects (VAOs)](docs/en.html#_vertex_buffer_objekte_vbo_und_vertex_array_objekte_vba)
- [ ] [1.3.3. Rendering](docs/en.html#_rendern)
- [ ] [1.3.4. Releasing resources](docs/en.html#_resourcenfreigabe)
- [ ] [1.4. The main program](docs/en.html#_das_hauptprogramm)

## 2. Tutorial 02: An alternative: the QOpenGLWindow class
- [x] [Chapter opening](docs/en.html#_tutorial_02_alternative_die_klasse_qopenglwindow)
- [x] [2.1. Using the class](docs/en.html#_verwendung_der_klasse)
- [x] [2.2. The QOpenGLWindow implementation](docs/en.html#_die_implementierung_der_klasse_qopenglwindow)
- [x] [2.2.1. Constructor](docs/en.html#_constructor)
- [x] [2.2.2. Event handlers](docs/en.html#_ereignisbehandlungsroutinen)
- [x] [2.2.3. Initialization](docs/en.html#_initialisierung)
- [x] [2.3. Drawing with an index buffer](docs/en.html#_zeichnen_mit_index_elementpuffern)
- [x] [2.3.1. Shader program](docs/en.html#_shaderprogramm): corrected shader names and linking in EN and PL and explained color interpolation. Tutorial 02 built with Qt 6.12.0 and MinGW on Windows; a framebuffer check compared interpolated colors at sample points. A visible window was not checked.
- [x] [2.3.2. Initializing interleaved vertex buffers](docs/en.html#_initialisierung_von_gemischten_vertex_puffern): explained the 24-float layout and buffer lifetime in both languages against the Tutorial 02 source and Qt 6.8 documentation.
- [x] [2.3.3. Index (element) buffer](docs/en.html#_element_indexpuffer)
- [x] [2.3.4. Attributes in an interleaved vertex array](docs/en.html#_attribute_im_gemischten_vertexarray)
- [x] [2.3.5. Releasing buffers](docs/en.html#_freigabe_der_puffer)
- [x] [2.3.6. Rendering](docs/en.html#_rendern_2)
- [x] [2.4. Summary](docs/en.html#_zusammenfassung): checked the rendering steps against Tutorial 02 and Qt 6.8 documentation. The example built with Qt 6.12 and MinGW on Windows; no visible window was checked for this section.

## 3. Tutorial 03: A rendering window embedded in QDialog
- [ ] [Chapter opening](docs/en.html#_tutorial_03_renderfenster_in_einem_qdialog_eingebettet)
- [ ] [3.1. Window container widgets](docs/en.html#_window_container_widgets)
- [ ] [3.2. Interaction and synchronization with rendering](docs/en.html#_interaktion_und_synchronisation_mit_dem_zeichnen)
- [ ] [3.2.1. One-off color changes at the press of a button](docs/en.html#_einmalige_%C3%A4nderungen_farbwechsel_auf_knopfdruck)
- [ ] [3.2.2. Animating a color change](docs/en.html#_animierte_farb%C3%A4nderung)
- [ ] [3.2.3. Summary](docs/en.html#_zusammenfassung_2)

## 4. Tutorial 04: Using QOpenGLWidget
- [x] [Chapter opening](docs/en.html#_tutorial_04_verwendung_des_qopenglwidget)
- [x] [4.1. What QOpenGLWidget provides](docs/en.html#_was_bietet_das_qopenglwidget)
- [x] [4.1.1. Adapting the inheritance hierarchy](docs/en.html#_anpassung_der_vererbungshierarchie)
- [x] [4.1.2. Initialization](docs/en.html#_initialisierung_2)
- [x] [4.1.3. Embedding in another QWidget](docs/en.html#_einbettung_in_ein_anderes_qwidget)
- [ ] [4.2. Performance comparison](docs/en.html#_performance_vergleich)
- [ ] [4.3. Transparency](docs/en.html#_transparenz)
- [ ] [4.3.1. With QOpenGLWidget](docs/en.html#_mit_qopenglwidget)
- [ ] [4.3.2. With QWindow-based OpenGL rendering windows](docs/en.html#_mit_qwindow_basierten_opengl_renderfenstern)

## 5. Tutorial 05: Mouse and keyboard input
- [ ] [Chapter opening](docs/en.html#_tutorial_05_maus_und_tastatureingaben)
- [ ] [5.1. Overview](docs/en.html#_%C3%BCberblick)
- [ ] [5.2. The OpenGLWindow base class](docs/en.html#_fenster_basisklasse_openglwindow)
- [ ] [5.3. The SceneView class: the concrete implementation](docs/en.html#_klasse_sceneview_die_konkrete_implementierung)
- [ ] [5.3.1. Class declaration](docs/en.html#_klassendeklaration)
- [ ] [5.3.2. How updates work](docs/en.html#_das_aktualisierungskonzept)
- [ ] [5.3.3. Using the SceneView class](docs/en.html#_verwendung_der_klasse_sceneview)
- [ ] [5.3.4. Implementing the SceneView class](docs/en.html#_implementierung_der_klasse_sceneview)
- [ ] [5.3.5. OpenGL initialization](docs/en.html#_opengl_initialisierung)
- [ ] [5.4. Keyboard and mouse input](docs/en.html#_tastatur_und_mauseingabe)
- [ ] [5.4.1. Tracking keyboard and mouse state](docs/en.html#_der_tastatur_und_maus_zustandsmanager)
- [ ] [5.4.2. The event loop and keyboard and mouse events](docs/en.html#_die_ereignisschleife_und_tastatur_mausevents)
- [ ] [5.4.3. Processing input and updating camera position and orientation](docs/en.html#_auswertung_der_eingabe_und_anpassung_der_kameraposition_und_ausrichtung)
- [ ] [5.4.4. Responding to pressed keys](docs/en.html#_auf_gedr%C3%BCckte_tasten_reagieren)
- [ ] [5.5. Shader programs](docs/en.html#_shaderprogramme_2)
- [ ] [5.6. Transformation matrices and the camera](docs/en.html#_transformationsmatrizen_und_kamera)
- [ ] [5.6.1. Transformations](docs/en.html#_transformationen)
- [ ] [5.6.2. Updating the World2View matrix](docs/en.html#_aktualisierung_der_world2view_matrix)
- [ ] [5.7. Drawable objects](docs/en.html#_zeichenobjekte)
- [ ] [5.7.1. Efficient rendering of large meshes](docs/en.html#_effizientes_zeichnen_gro%C3%9Fer_geometrien)
- [ ] [5.7.2. Managing drawable objects](docs/en.html#_verwaltung_von_zeichenobjekten)
- [ ] [5.7.3. Drawable #1: a grid in the XZ plane](docs/en.html#_zeichenobjekt_1_gitterraster_in_x_z_ebene)
- [ ] [A grid that fades with distance](docs/en.html#_gitter_mit_abblendung_in_der_tiefe)
- [ ] [5.7.4. Drawable #2: many boxes](docs/en.html#_zeichenobjekt_2_viele_viele_boxen)
- [ ] [Creating OpenGL buffers: the Vertex struct](docs/en.html#_erstellung_der_opengl_puffer_struct_vertex)
- [ ] [Initializing the vertex and index buffers for the boxes](docs/en.html#_initialisieren_der_vertex_und_elementpuffer_f%C3%BCr_die_boxen)
- [ ] [The BoxMesh class](docs/en.html#_die_klasse_boxmesh)
- [ ] [5.8. Antialiasing](docs/en.html#_antialiasing)

## 6. Tutorial 06: Error handling and profiling with QOpenGLDebugLogger and QOpenGLTimeMonitor
- [ ] [Chapter opening](docs/en.html#_tutorial_06_fehlerbehandlung_und_und_profiling_mit_qopengldebuglogger_und_qopengltimemonitor)
- [ ] [6.1. Error handling](docs/en.html#_fehlerbehandlung)
- [ ] [6.1.1. Exceptions in Qt](docs/en.html#_exceptions_und_qt)
- [ ] [An example exception class](docs/en.html#_beispiel_f%C3%BCr_eine_exceptionklasse)
- [ ] [QApplication::notify](docs/en.html#_qapplicationnotify)
- [ ] [6.1.2. The Qt message handler](docs/en.html#_qt_messagehandler)
- [ ] [6.1.3. QOpenGLDebugLogger](docs/en.html#_qopengldebuglogger)
- [ ] [6.2. Profiling and performance tuning](docs/en.html#_profiling_und_performance_tuning)
- [ ] [6.2.1. GPU and CPU profiling](docs/en.html#_gpu_und_cpu_profiling)

## 7. Tutorial 07: Highlighting and selecting surfaces
- [ ] [Chapter opening](docs/en.html#_tutorial_07_markierenausw%C3%A4hlen_von_fl%C3%A4chen)
- [ ] [7.1. Option 1: ray casting](docs/en.html#_option_1_strahlenverfolgung)
- [ ] [7.1.1. Detecting mouse clicks](docs/en.html#_erkennung_von_mausklick_ereignissen)
- [ ] [7.1.2. Finding the clicked objects](docs/en.html#_finden_von_angeklickten_objekten)
- [ ] [7.1.3. Implementing the pick function](docs/en.html#_die_pick_implementierung)
- [ ] [7.1.4. Picking performance](docs/en.html#_picking_performance)
- [ ] [7.1.5. Coloring selected objects](docs/en.html#_einf%C3%A4rben_ausgew%C3%A4hlter_objekte)
- [ ] [7.2. Option 2: false-color rendering](docs/en.html#_option_2_falschfarbenrendering)
- [ ] [7.2.1. An optimization for quasi-static scenes](docs/en.html#_optimierungsidee_f%C3%BCr_quasi_statische_szenen)

## 8. Tutorial 08: Textures with QOpenGLTexture
- [ ] [Chapter opening](docs/en.html#_tutorial_08_texturen_mit_qopengltexture)
- [ ] [8.1. Initializing textures](docs/en.html#_initialisierung_von_texturen)
- [ ] [8.1.1. Binding a texture to a shader](docs/en.html#_shader_texture_verkn%C3%BCpfung)
- [ ] [8.2. Using textures](docs/en.html#_verwendung_der_texture)
- [ ] [8.2.1. Shader](docs/en.html#_shader)
- [ ] [8.2.2. Binding the textures](docs/en.html#_einbinden_der_texturen)

## 9. Tutorial 09: Rendering to a framebuffer and applying convolution filters
- [ ] [Chapter opening](docs/en.html#_tutorial_09_render_in_eine_framebuffer_und_verwendung_von_kernel_effekten)
- [ ] [9.1. Initializing the framebuffer](docs/en.html#_initialisierung_des_framebuffers)
- [ ] [9.2. Resizing](docs/en.html#_gr%C3%B6%C3%9Fenanpassung)
- [ ] [9.3. Using the framebuffer](docs/en.html#_verwendung_des_framebuffers)
- [ ] [9.3.1. Rendering into the framebuffer](docs/en.html#_rendern_in_den_framebuffer)
- [ ] [9.3.2. Restoring the previous framebuffer](docs/en.html#_zur%C3%BCcksetzen_des_framebuffers)
- [ ] [9.3.3. Binding the framebuffer texture](docs/en.html#_einbinden_der_framebuffer_texture)
- [ ] [9.3.4. Displaying the rendered image with a convolution filter](docs/en.html#_zeichnen_des_gerenderten_bilden_auf_den_bildschirm_mit_kernel_effekten)

## 10. Building Qt and OpenGL projects with CMake and deploying applications
- [ ] [Chapter opening](docs/en.html#_tutorial_xx_cmake_als_buildsystem_f%C3%BCr_qt_und_opengl_und_deployment_von_qtopengl_anwendungen)
- [ ] [10.1. CMakeLists.txt for OpenGL applications](docs/en.html#_cmakelists_txt_f%C3%BCr_opengl_anwendungen)
- [ ] [10.1.1. Building](docs/en.html#_erstellung)
- [ ] [Linux](docs/en.html#_linux)
- [ ] [Building with a custom Qt version](docs/en.html#_mit_eigener_qt_version_bauen)
- [ ] [macOS](docs/en.html#_macos)
- [ ] [Windows](docs/en.html#_windows)
- [ ] [10.1.2. Deployment](docs/en.html#_deployment)
- [ ] [Windows](docs/en.html#_windows_2)
- [ ] [macOS](docs/en.html#_macos_2)
