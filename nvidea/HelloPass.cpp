#include "llvm/IR/Function.h"
#include "llvm/IR/PassManager.h"
#include "llvm/Pass.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/Passes/PassPlugin.h"

using namespace llvm;

namespace {

// 1. Define the Pass
// We inherit from PassInfoMixin to hook into the New Pass Manager
struct HelloPass : public PassInfoMixin<HelloPass> {
    
    // The main entry point. LLVM calls this method for every Function in the code.
    PreservedAnalyses run(Function &F, FunctionAnalysisManager &FAM) {
        
        // F.getName() retrieves the function name from the Source Code
        errs() << "NVIDIA Candidate found function: " << F.getName() << "\n";

        // We didn't modify the code (yet), so we return All
        return PreservedAnalyses::all();
    }
};

} // end anonymous namespace

// 2. Register the Pass
// This boilerplate code tells LLVM "Hey, I have a plugin named HelloPass"
extern "C" LLVM_ATTRIBUTE_WEAK ::llvm::PassPluginLibraryInfo
llvmGetPassPluginInfo() {
    return {
        LLVM_PLUGIN_API_VERSION, "HelloPass", LLVM_VERSION_STRING,
        [](PassBuilder &PB) {
            PB.registerPipelineParsingCallback(
                [](StringRef Name, FunctionPassManager &FPM,
                   ArrayRef<PassBuilder::PipelineElement>) {
                    if (Name == "hello-pass") {
                        FPM.addPass(HelloPass());
                        return true;
                    }
                    return false;
                });
        }};
}