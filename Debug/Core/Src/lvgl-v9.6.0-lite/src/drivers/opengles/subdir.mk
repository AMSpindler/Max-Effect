################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_debug.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_driver.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_egl.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_glfw.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_pbuffer.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_texture.c 

OBJS += \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_debug.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_driver.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_egl.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_glfw.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_pbuffer.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_texture.o 

C_DEPS += \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_debug.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_driver.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_egl.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_glfw.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_pbuffer.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_texture.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/%.o Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/%.su Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/%.cyclo: ../Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/%.c Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/FFT-implementation-in-C-reduced" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/UI_headers" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/Audio_header" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/Include" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-drivers-2f-opengles

clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-drivers-2f-opengles:
	-$(RM) ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_debug.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_debug.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_debug.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_debug.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_driver.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_driver.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_driver.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_driver.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_egl.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_egl.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_egl.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_egl.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_glfw.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_glfw.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_glfw.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_glfw.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_pbuffer.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_pbuffer.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_pbuffer.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_pbuffer.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_texture.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_texture.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_texture.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/opengles/lv_opengles_texture.su

.PHONY: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-drivers-2f-opengles

