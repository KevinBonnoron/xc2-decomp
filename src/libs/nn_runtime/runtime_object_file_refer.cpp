// Original file name unknown. At 0x71000001ac the game branches to 0x71000001b0.
// Defining the target in this unit folds the branch to a ret.
extern "C" void __nnDetailNintendoSdkRuntimeObjectFile();

extern "C" void __nnDetailNintendoSdkRuntimeObjectFileRefer() { __nnDetailNintendoSdkRuntimeObjectFile(); }
