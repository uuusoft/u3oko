/**
\file       vulkan-helpers-funcs.cpp
\author     Erashov Anton erashov2026@proton.me
\date       21.12.2026
*/
#include "../../../-libs-gpgpu-includes-int.hpp"
#include "../vulkan-impl.hpp"

#if (U3_ENABLED_VULKAN_SUPPORT)

namespace libs::gpgpu::impls::vulkan::helpers
{
using LibHandle = void*;

LibHandle
loadVulkanLib ()
{
  LibHandle lib = dlopen ("libvulkan.so.1", RTLD_NOW | RTLD_LOCAL);
  return lib ? lib : dlopen ("libvulkan.so", RTLD_NOW | RTLD_LOCAL);
}


void*
getProc (LibHandle lib, const char* name)
{
  return dlsym (lib, name);
}


void
closeVulkanLib (LibHandle lib)
{
  if (lib)
    dlclose (lib);
}


bool
isVulkanComputeSupported ()
{
  LibHandle lib = loadVulkanLib ();
  if (!lib)
    return false;   // Vulkan loader not installed

  auto vkGetInstanceProcAddr = (PFN_vkGetInstanceProcAddr) getProc (lib, "vkGetInstanceProcAddr");
  if (!vkGetInstanceProcAddr)
  {
    closeVulkanLib (lib);
    return false;
  }

  auto vkCreateInstance = (PFN_vkCreateInstance) vkGetInstanceProcAddr (nullptr, "vkCreateInstance");
  if (!vkCreateInstance)
  {
    closeVulkanLib (lib);
    return false;
  }

  // 1. Create a minimal headless instance
  VkApplicationInfo appInfo {};
  appInfo.sType      = VK_STRUCTURE_TYPE_APPLICATION_INFO;
  appInfo.apiVersion = VK_API_VERSION_1_1;   // Adjust to your minimum required version (e.g., 1.0, 1.2, 1.3)

  VkInstanceCreateInfo createInfo {};
  createInfo.sType            = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
  createInfo.pApplicationInfo = &appInfo;

  VkInstance instance = VK_NULL_HANDLE;
  if (vkCreateInstance (&createInfo, nullptr, &instance) != VK_SUCCESS)
  {
    closeVulkanLib (lib);
    return false;   // No compatible ICD/driver found
  }

  // Load instance-level functions needed for inspection
  auto vkEnumeratePhysicalDevices               = (PFN_vkEnumeratePhysicalDevices) vkGetInstanceProcAddr (instance, "vkEnumeratePhysicalDevices");
  auto vkGetPhysicalDeviceProperties            = (PFN_vkGetPhysicalDeviceProperties) vkGetInstanceProcAddr (instance, "vkGetPhysicalDeviceProperties");
  auto vkGetPhysicalDeviceQueueFamilyProperties = (PFN_vkGetPhysicalDeviceQueueFamilyProperties) vkGetInstanceProcAddr (instance, "vkGetPhysicalDeviceQueueFamilyProperties");
  auto vkDestroyInstance                        = (PFN_vkDestroyInstance) vkGetInstanceProcAddr (instance, "vkDestroyInstance");

  // 2. Check for physical devices
  uint32_t deviceCount = 0;
  vkEnumeratePhysicalDevices (instance, &deviceCount, nullptr);
  if (deviceCount == 0)
  {
    vkDestroyInstance (instance, nullptr);
    closeVulkanLib (lib);
    return false;
  }

  std::vector< VkPhysicalDevice > devices (deviceCount);
  vkEnumeratePhysicalDevices (instance, &deviceCount, devices.data ());

  bool hasComputeDevice = false;

  // 3. Inspect devices for Compute Queue support
  for (const auto& device : devices)
  {
    VkPhysicalDeviceProperties props;
    vkGetPhysicalDeviceProperties (device, &props);

    // Optional: Skip CPU software rasterizers (like SwiftShader or llvmpipe) if you strictly want hardware GPU compute
    if (props.deviceType == VK_PHYSICAL_DEVICE_TYPE_CPU)
    {
      continue;
    }

    uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties (device, &queueFamilyCount, nullptr);
    std::vector< VkQueueFamilyProperties > queueFamilies (queueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties (device, &queueFamilyCount, queueFamilies.data ());

    for (const auto& qf : queueFamilies)
    {
      if (qf.queueFlags & VK_QUEUE_COMPUTE_BIT)
      {
        std::cout << "Compatible compute device found: " << props.deviceName << "\n";
        hasComputeDevice = true;
        break;
      }
    }
    if (hasComputeDevice)
      break;
  }

  vkDestroyInstance (instance, nullptr);
  closeVulkanLib (lib);
  return hasComputeDevice;
}


std::string
deviceTypeToString (VkPhysicalDeviceType type)
{
  switch (type)
  {
  case VK_PHYSICAL_DEVICE_TYPE_OTHER:
    return "Other";
  case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
    return "Integrated GPU";
  case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:
    return "Discrete GPU";
  case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU:
    return "Virtual GPU";
  case VK_PHYSICAL_DEVICE_TYPE_CPU:
    return "CPU";
  default:
    return "Unknown";
  }
}


std::string
physicalDevicePropertiesToString (const VkPhysicalDeviceProperties& props)
{
  std::ostringstream oss;

  // Decode Vulkan API version
  uint32_t major = VK_API_VERSION_MAJOR (props.apiVersion);
  uint32_t minor = VK_API_VERSION_MINOR (props.apiVersion);
  uint32_t patch = VK_API_VERSION_PATCH (props.apiVersion);

  oss << "Device Name:    " << props.deviceName << "\n"
      << "Device Type:    " << deviceTypeToString (props.deviceType) << "\n"
      << "API Version:    " << major << "." << minor << "." << patch << "\n"
      << "Driver Version: " << props.driverVersion << "\n"
      << "Vendor ID:      0x" << std::hex << std::uppercase << props.vendorID << "\n"
      << "Device ID:      0x" << props.deviceID << std::dec << "\n";

  // Optional: Add key limits (e.g., for compute shaders)
  oss << "Max Compute Shared Memory: "
      << props.limits.maxComputeSharedMemorySize << " bytes\n"
      << "Max Compute Workgroup Invocations: "
      << props.limits.maxComputeWorkGroupInvocations << "\n";

  return oss.str ();
}


auto
compileGlslToSpirv (
  const std::string_view glslSource,
  const std::string&     shaderName) -> std::vector< uint32_t >
{
  shaderc::Compiler       compiler;
  shaderc::CompileOptions options;

  options.SetOptimizationLevel (shaderc_optimization_level_performance);

  shaderc::SpvCompilationResult result = compiler.CompileGlslToSpv (
    std::string (glslSource),
    shaderc_glsl_compute_shader,
    shaderName.c_str (),
    options);

  if (result.GetCompilationStatus () != shaderc_compilation_status_success)
  {
    throw std::runtime_error ("Shader compilation failed: " + result.GetErrorMessage ());
  }

  return { result.cbegin (), result.cend () };
}
}   // namespace libs::gpgpu::impls::vulkan::helpers

#endif


#if 0
std::vector<uint32_t> CompileGLSLToSPIRV(EShLanguage stage, const std::string& source) {
    // 1. Initialize glslang once per process before compiling
    glslang::InitializeProcess();

    // 2. Create the TShader object for the target stage (e.g., EShLangVertex, EShLangFragment)
    glslang::TShader shader(stage);
    const char* shaderStrings[1] = { source.c_str() };
    shader.setStrings(shaderStrings, 1);

    // 3. Configure input language, client API, and target SPIR-V version
    const int clientInputSemanticsVersion = 100; // maps to, say, #define VULKAN 100
    const glslang::EShTargetClientVersion vulkanClientVersion = glslang::EShTargetVulkan_1_3;
    const glslang::EShTargetLanguageVersion targetVersion = glslang::EShTargetSpv_1_6;

    shader.setEnvInput(glslang::EShSourceGlsl, stage, glslang::EShClientVulkan, clientInputSemanticsVersion);
    shader.setEnvClient(glslang::EShClientVulkan, vulkanClientVersion);
    shader.setEnvTarget(glslang::EShTargetSpv, targetVersion);

    // 4. Parse the shader source using default hardware resource limits
    const TBuiltInResource* resources = GetDefaultResources();
    EShMessages messages = static_cast<EShMessages>(EShMsgSpvRules | EShMsgVulkanRules);

    if (!shader.parse(resources, 450, false, messages)) {
        std::cerr << "GLSL Parsing Failed:\n" << shader.getInfoLog() << "\n" << shader.getInfoDebugLog() << std::endl;
        glslang::FinalizeProcess();
        return {};
    }

    // 5. Link the shader into a TProgram
    glslang::TProgram program;
    program.addShader(&shader);

    if (!program.link(messages)) {
        std::cerr << "GLSL Linking Failed:\n" << program.getInfoLog() << "\n" << program.getInfoDebugLog() << std::endl;
        glslang::FinalizeProcess();
        return {};
    }

    // 6. Convert the intermediate representation to SPIR-V
    std::vector<uint32_t> spirv;
    glslang::GlslangToSpv(*program.getIntermediate(stage), spirv);

    // 7. Clean up glslang resources when completely done compiling
    glslang::FinalizeProcess();
    return spirv;
#endif


#if 0
// Helper to find suitable memory type
uint32_t
findMemoryType (vk::PhysicalDevice physDevice, uint32_t typeFilter, vk::MemoryPropertyFlags properties)
{
  auto memProps = physDevice.getMemoryProperties ();
  for (uint32_t i = 0; i < memProps.memoryTypeCount; i++)
  {
    if ((typeFilter & (1 << i)) && (memProps.memoryTypes[i].propertyFlags & properties) == properties)
    {
      return i;
    }
  }
  throw std::runtime_error ("Failed to find suitable memory type!");
}

// Helper to load SPIR-V binary
std::vector< uint32_t >
readShader (const std::string& filename)
{
  std::ifstream           file (filename, std::ios::ate | std::ios::binary);
  size_t                  fileSize = (size_t) file.tellg ();
  std::vector< uint32_t > buffer (fileSize / sizeof (uint32_t));
  file.seekg (0);
  file.read (reinterpret_cast< char* > (buffer.data ()), fileSize);
  return buffer;
}


void
runComputeAddition (
  vk::Device         device,
  vk::PhysicalDevice physDevice,
  vk::Queue          computeQueue,
  vk::CommandPool    cmdPool)
{
  // 1. Data in RAM
  std::vector< float > hostData      = { 1.0f, 2.0f, 3.0f, 4.0f, 5.0f };
  const float          constantToAdd = 10.0f;
  vk::DeviceSize       bufferSize    = hostData.size () * sizeof (float);

  // 2. Create Buffer (Storage + Host Visible for direct RAM copy)
  vk::BufferCreateInfo bufferInfo ({}, bufferSize, vk::BufferUsageFlagBits::eStorageBuffer, vk::SharingMode::eExclusive);
  vk::Buffer           buffer = device.createBuffer (bufferInfo);

  vk::MemoryRequirements memReqs = device.getBufferMemoryRequirements (buffer);
  vk::MemoryAllocateInfo allocInfo (
    memReqs.size,
    findMemoryType (physDevice, memReqs.memoryTypeBits, vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent));
  vk::DeviceMemory bufferMemory = device.allocateMemory (allocInfo);
  device.bindBufferMemory (buffer, bufferMemory, 0);

  // 3. Copy Data from RAM to GPU Buffer
  void* mappedData = device.mapMemory (bufferMemory, 0, bufferSize);
  std::memcpy (mappedData, hostData.data (), static_cast< size_t > (bufferSize));
  device.unmapMemory (bufferMemory);

  // 4. Setup Descriptor Set & Pipeline Layout (with Push Constant)
  vk::DescriptorSetLayoutBinding binding (0, vk::DescriptorType::eStorageBuffer, 1, vk::ShaderStageFlagBits::eCompute);
  vk::DescriptorSetLayout        descSetLayout = device.createDescriptorSetLayout ({ {}, 1, &binding });

  struct PushConstants {
    float    addValue;
    uint32_t count;
  };

  vk::PushConstantRange pushRange (vk::ShaderStageFlagBits::eCompute, 0, sizeof (PushConstants));
  vk::PipelineLayout    pipelineLayout = device.createPipelineLayout ({ {}, 1, &descSetLayout, 1, &pushRange });

  // 5. Create Compute Pipeline
  auto                              spirv        = readShader ("add.spv");
  vk::ShaderModule                  shaderModule = device.createShaderModule ({ {}, spirv.size () * sizeof (uint32_t), spirv.data () });
  vk::PipelineShaderStageCreateInfo stageInfo ({}, vk::ShaderStageFlagBits::eCompute, shaderModule, "main");
  vk::ComputePipelineCreateInfo     pipelineInfo ({}, stageInfo, pipelineLayout);
  vk::Pipeline                      pipeline = device.createComputePipeline (nullptr, pipelineInfo).value;

  // 6. Allocate & Update Descriptor Set
  vk::DescriptorPoolSize poolSize (vk::DescriptorType::eStorageBuffer, 1);
  vk::DescriptorPool     descPool = device.createDescriptorPool ({ {}, 1, 1, &poolSize });
  vk::DescriptorSet      descSet  = device.allocateDescriptorSets ({ descPool, 1, &descSetLayout })[0];

  vk::DescriptorBufferInfo descBufferInfo (buffer, 0, bufferSize);
  vk::WriteDescriptorSet   writeDesc (descSet, 0, 0, 1, vk::DescriptorType::eStorageBuffer, nullptr, &descBufferInfo);
  device.updateDescriptorSets (1, &writeDesc, 0, nullptr);

  // 7. Record & Submit Command Buffer
  vk::CommandBuffer cmd = device.allocateCommandBuffers ({ cmdPool, vk::CommandBufferLevel::ePrimary, 1 })[0];
  cmd.begin ({ vk::CommandBufferUsageFlagBits::eOneTimeSubmit });
  cmd.bindPipeline (vk::PipelineBindPoint::eCompute, pipeline);
  cmd.bindDescriptorSets (vk::PipelineBindPoint::eCompute, pipelineLayout, 0, 1, &descSet, 0, nullptr);

  PushConstants pcs { constantToAdd, static_cast< uint32_t > (hostData.size ()) };
  cmd.pushConstants (pipelineLayout, vk::ShaderStageFlagBits::eCompute, 0, sizeof (PushConstants), &pcs);

  uint32_t groupCount = (static_cast< uint32_t > (hostData.size ()) + 255) / 256;
  cmd.dispatch (groupCount, 1, 1);
  cmd.end ();

  vk::SubmitInfo submitInfo (0, nullptr, nullptr, 1, &cmd);
  computeQueue.submit (1, &submitInfo, nullptr);
  computeQueue.waitIdle ();

  // 8. Read Back Results to RAM
  mappedData = device.mapMemory (bufferMemory, 0, bufferSize);
  std::memcpy (hostData.data (), mappedData, static_cast< size_t > (bufferSize));
  device.unmapMemory (bufferMemory);

  for (float val : hostData)
  {
    std::cout << val << " ";   // Outputs: 11 12 13 14 15
  }

  // Cleanup omitted for brevity (destroy pipeline, layouts, pool, shader, buffer, memory)
}

#endif
