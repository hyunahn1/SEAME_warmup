# Quick Start Guide

## Prerequisites

- Qt 6.8 or later installed
- CMake 3.16 or later
- C++17 compatible compiler (GCC, Clang, or MSVC)

## Installation & Build

### Option 1: Using Build Script (Recommended)

```bash
cd Module04/exercise00
chmod +x run.sh
./run.sh
```

### Option 2: Manual Build

```bash
cd Module04/exercise00
mkdir build
cd build
cmake -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x.x/macos ..
make
./RacingGame
```

### Option 3: Qt Creator

1. Open Qt Creator
2. File → Open File or Project
3. Select `CMakeLists.txt`
4. Configure project with Qt 6 kit
5. Build and run (Ctrl+R / Cmd+R)

## Usage

### Starting a Race

1. Launch the application
2. Click **Start Race** button
3. Watch cars race in real-time
4. First car to cross the finish line wins

### Controls

| Button | Function |
|--------|----------|
| Start Race | Begin race simulation |
| Pause | Temporarily stop all cars |
| Reset | Return cars to starting position |

### Understanding the Display

- **Green Track Area**: Race course
- **Colored Rectangles**: Individual cars (Red, Blue, Green, Yellow, Purple)
- **Red Line**: Finish line marker
- **Status Bar**: Current race status and rankings
- **Position Updates**: Real-time in status bar

## Technical Details

### What's Happening Behind the Scenes

When you click "Start Race":

1. **Thread Creation**: 5 worker threads are spawned
2. **Worker Assignment**: Each thread controls one car
3. **Movement Loop**: Each worker repeatedly moves its car
4. **Synchronization**: QMutex prevents data races
5. **Communication**: Signals notify GUI of position changes
6. **Rendering**: Main thread updates display at 60 FPS
7. **Completion**: Workers terminate when cars finish

### Thread Architecture

```
Main Thread
├── UI Event Loop
├── Render Loop (60 FPS)
└── Signal Processing

Worker Thread 1 → Car 1 Movement
Worker Thread 2 → Car 2 Movement
Worker Thread 3 → Car 3 Movement
Worker Thread 4 → Car 4 Movement
Worker Thread 5 → Car 5 Movement
```

## Troubleshooting

### Qt Not Found

**Error**: `Could not find a package configuration file provided by "Qt6"`

**Solution**: Specify Qt path explicitly:
```bash
cmake -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x.x/macos ..
```

Find your Qt installation:
```bash
find ~ -name "Qt6Config.cmake" 2>/dev/null
```

### Build Errors

**Issue**: Compilation fails

**Solutions**:
1. Ensure C++17 support: Check compiler version
2. Clean build directory: `rm -rf build && mkdir build`
3. Verify Qt installation: Check Qt Creator settings
4. Update CMake: `brew install cmake` (macOS)

### Runtime Issues

**Application Crashes**:
- Check console for debug messages
- Verify Qt libraries are accessible
- Ensure proper dylib paths (macOS)

**Cars Not Moving**:
- Click "Start Race" button
- Check console for "Race starting" message
- Verify threads are created successfully

**UI Unresponsive**:
- This should not occur (GUI on main thread)
- If it does, report as bug

## Performance Notes

- **CPU Usage**: ~5-10% on modern systems
- **Memory**: ~50MB typical
- **Threads**: 6 total (1 main + 5 workers)
- **Frame Rate**: 60 FPS render rate
- **Update Rate**: 20 Hz per car movement

## Code Examples

### Inspecting Thread Behavior

Add debug output in `CarWorker::run()`:

```cpp
qDebug() << "Thread ID:" << QThread::currentThreadId() 
         << "Car:" << m_car->name();
```

### Adjusting Car Speed

Modify in `RacingGame::createCars()`:

```cpp
car->setSpeed(10);  // Increase from default 5
```

### Changing Update Rate

Modify in `CarWorker::run()`:

```cpp
QThread::msleep(30);  // Slower (was 50ms)
```

## Development Tips

### Adding More Cars

1. Modify `createCars()` to add more car data
2. Adjust track widget height accordingly
3. Update thread creation loop

### Implementing Collision Detection

1. Add position checking in `CarWorker::run()`
2. Compare positions with other cars
3. Emit collision signal if positions overlap
4. Handle in main window

### Adding Sound Effects

1. Include `QtMultimedia` in CMakeLists.txt
2. Load sound files (engine, finish)
3. Play on appropriate signals

## Learning Objectives

After running this application, you should understand:

- ✓ How QThread manages concurrent execution
- ✓ Why GUI updates must occur in main thread
- ✓ How signals/slots enable thread communication
- ✓ When and why to use QMutex
- ✓ The moveToThread pattern vs QThread inheritance
- ✓ Proper thread cleanup with deleteLater()

## Next Steps

### Experiment
- Modify car speeds
- Add more cars
- Change colors
- Adjust track length

### Extend
- Implement lap counting
- Add difficulty levels
- Create multiple races
- Build tournament mode

### Optimize
- Profile thread performance
- Measure lock contention
- Optimize render loop
- Reduce memory allocations

## Resources

- **Qt Documentation**: https://doc.qt.io/qt-6/
- **Threading Basics**: https://doc.qt.io/qt-6/thread-basics.html
- **Signal/Slot**: https://doc.qt.io/qt-6/signalsandslots.html
- **Code Repository**: Check project README.md

## Support

For issues or questions:
1. Check console debug output
2. Review code comments
3. Consult Qt documentation
4. Examine signal/slot connections

---

**Ready to race?** Run `./run.sh` or press F5 in Qt Creator!
