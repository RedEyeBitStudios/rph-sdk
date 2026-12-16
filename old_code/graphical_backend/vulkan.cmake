find_package(Vulkan)

add_compile_definitions(
        RDN_SUPPORTED_GRAPHICAL_BACKEND_VULKAN=1
        RDN_VULKAN_PCI_VENDOR_AMD=0x1002
        RDN_VULKAN_PCI_VENDOR_NVIDIA=0x10de
        RDN_VULKAN_PCI_VENDOR_INTEL=0x8086
        RDN_VULKAN_PCI_VENDOR_ARM=0x13b5
        RDN_VULKAN_OPTIONAL_INSTANCE_LAYERS="VK_LAYER_KHRONOS_validation"
        RDN_VULKAN_OPTIONAL_INSTANCE_EXTENSIONS="VK_EXT_debug_utils"
        RDN_VULKAN_REQUIRED_DEVICE_EXTENSIONS="VK_KHR_buffer_device_address","VK_KHR_create_renderpass2","VK_KHR_shader_float16_int8","VK_KHR_16bit_storage","VK_KHR_shader_draw_parameters","VK_KHR_separate_depth_stencil_layouts","VK_KHR_driver_properties"
        RDN_VULKAN_OPTIONAL_DEVICE_EXTENSIONS="VK_KHR_ray_tracing_pipeline","VK_EXT_mesh_shader","VK_KHR_spirv_1_4","VK_KHR_acceleration_structure","VK_EXT_descriptor_indexing","VK_KHR_deferred_host_operations","VK_KHR_shader_float_controls"
)