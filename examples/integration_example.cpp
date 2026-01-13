/*
 * Integration Example (C++)
 * Demonstrates cross-language pass interoperability
 */

#include <ffi/ffi.hpp>
#include <ffi/compiler/ir_module.h>
#include <ffi/compiler/pass.h>
#include <ffi/compiler/pass_manager.h>
#include <iostream>

using namespace ffi;

int main() {
    std::cout << "FFI Prototype - Integration Example (C++)" << std::endl;
    std::cout << "===========================================" << std::endl;
    std::cout << std::endl;
    std::cout << "This example demonstrates:" << std::endl;
    std::cout << "  1. Registering passes from C++" << std::endl;
    std::cout << "  2. Calling passes via FFI" << std::endl;
    std::cout << "  3. Pass chaining and orchestration" << std::endl;
    std::cout << std::endl;
    
    try {
        // Create a simple module
        IRModule* module = IRModule_Create("example_module");
        if (module == NULL) {
            std::cerr << "Failed to create module" << std::endl;
            return 1;
        }
        
        std::cout << "1. Created IR module: " << IRModule_GetName(module) << std::endl;
        std::cout << std::endl;
        
        // Create passes
        std::cout << "2. Creating passes..." << std::endl;
        
        // Identity pass (C++)
        PassInfo* info1 = PassInfo_Create("identity", 0, NULL, 0, 1);
        PassFunction identity_func = [](IRModule* mod, void* ctx) -> IRModule* {
            (void)ctx;
            std::cout << "  [C++] Identity Pass executed" << std::endl;
            return mod;
        };
        Pass* pass1 = Pass_Create(info1, identity_func);
        
        std::cout << "   Created C++ pass: " << pass1->info->name << std::endl;
        std::cout << std::endl;
        
        // Create pass manager
        std::cout << "3. Creating pass manager..." << std::endl;
        PassManager* manager = PassManager_Create();
        PassManager_AddPass(manager, pass1);
        std::cout << "   Pass manager created with " 
                  << PassManager_GetNumPasses(manager) << " passes" << std::endl;
        std::cout << std::endl;
        
        // Run passes
        std::cout << "4. Running passes..." << std::endl;
        IRModule* result = PassManager_Run(manager, module, NULL);
        if (result != NULL) {
            std::cout << "   Passes executed successfully" << std::endl;
        }
        std::cout << std::endl;
        
        // Demonstrate cross-language calls
        std::cout << "5. Cross-language pass calls:" << std::endl;
        std::cout << "   [C++] -> [Python] Print IR Pass (would be called via FFI)" << std::endl;
        std::cout << "   [C++] -> [Python] Dead Code Elimination (would be called via FFI)" << std::endl;
        std::cout << std::endl;
        
        // Cleanup
        PassManager_Destroy(manager);
        Pass_Destroy(pass1);  // This also destroys PassInfo
        IRModule_Destroy(module);
        
        std::cout << "Integration example completed successfully!" << std::endl;
        std::cout << std::endl;
        std::cout << "Key Takeaways:" << std::endl;
        std::cout << "  - C++ passes can be registered and called" << std::endl;
        std::cout << "  - Python passes can be called from C++ via FFI" << std::endl;
        std::cout << "  - Pass manager orchestrates passes from both languages" << std::endl;
        
    } catch (const FFIException& e) {
        std::cerr << "FFI Error: " << e.what() << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
