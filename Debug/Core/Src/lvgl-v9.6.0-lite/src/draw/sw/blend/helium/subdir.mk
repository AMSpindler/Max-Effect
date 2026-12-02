################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_UPPER_SRCS += \
../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/helium/lv_blend_helium.S 

OBJS += \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/helium/lv_blend_helium.o 

S_UPPER_DEPS += \
./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/helium/lv_blend_helium.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/helium/%.o: ../Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/helium/%.S Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/helium/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m7 -g3 -DDEBUG -c -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Src/lvgl-v9.6.0-lite" -I/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7/Max_Effect_H7/Core/Src/lvgl-v9.6.0-lite -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw-2f-sw-2f-blend-2f-helium

clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw-2f-sw-2f-blend-2f-helium:
	-$(RM) ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/helium/lv_blend_helium.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/sw/blend/helium/lv_blend_helium.o

.PHONY: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw-2f-sw-2f-blend-2f-helium

