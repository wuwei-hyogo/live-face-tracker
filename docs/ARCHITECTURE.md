# Architecture

Live Face Tracker is intentionally small. The reusable detection logic lives in `src/tracker.cpp` and `include/live_face_tracker/tracker.hpp`. The desktop camera app lives in `src/main.cpp`.

## Processing Pipeline

```text
Camera frame
  -> resize for face detection
  -> grayscale conversion
  -> histogram equalization
  -> Haar cascade face detection
  -> background subtraction for moving regions
  -> draw boxes and labels
  -> display frame
```

## Main Components

`live_face_tracker_core`

CMake library target used by desktop, Android, and iOS builds.

`live_face_tracker`

Desktop executable target. It is disabled automatically for Android and iOS.

`AppOptions`

Stores command-line options such as camera index, cascade path, detection scale, and motion detection state.

`parse_args`

Parses command-line flags and validates basic option shape.

`resolve_cascade_path`

Finds the Haar cascade model. It uses the explicit `--cascade` path first, then tries common OpenCV sample locations.

`draw_face_box`

Draws green face boxes and face labels.

`draw_motion_boxes`

Draws moving-object boxes after contour extraction.

`main`

Initializes OpenCV, opens the camera, runs the frame loop, and handles quitting.

`Tracker`

Loads the face cascade, runs face and motion detection, and draws detection boxes.

## OpenCV Modules

- `core`: basic OpenCV data structures
- `imgproc`: resize, grayscale conversion, histogram equalization, thresholding, morphology, contours
- `objdetect`: Haar cascade face detector
- `video`: background subtraction
- `videoio`: camera capture
- `highgui`: preview window and keyboard input

## Design Notes

The project uses Haar cascade detection because it is lightweight and ships with OpenCV. It is a good starting point for a simple open-source C++ camera demo.

For better accuracy, future versions could add:

- OpenCV DNN face detection
- Object tracking between detections
- Configurable motion sensitivity
- FPS display
- Unit tests for argument parsing and utility functions
