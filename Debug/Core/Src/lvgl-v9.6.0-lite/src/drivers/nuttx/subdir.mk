################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_cache.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_entry.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_fbdev.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_image_cache.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_lcd.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_libuv.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_mouse.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_profiler.c \
../Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_touchscreen.c 

OBJS += \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_cache.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_entry.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_fbdev.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_image_cache.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_lcd.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_libuv.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_mouse.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_profiler.o \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_touchscreen.o 

C_DEPS += \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_cache.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_entry.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_fbdev.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_image_cache.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_lcd.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_libuv.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_mouse.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_profiler.d \
./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_touchscreen.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/%.o Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/%.su Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/%.cyclo: ../Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/%.c Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/FFT-implementation-in-C-reduced" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/UI_headers" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/Audio_header" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/Include" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-drivers-2f-nuttx

clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-drivers-2f-nuttx:
	-$(RM) ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_cache.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_cache.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_cache.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_cache.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_entry.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_entry.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_entry.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_entry.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_fbdev.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_fbdev.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_fbdev.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_fbdev.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_image_cache.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_image_cache.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_image_cache.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_image_cache.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_lcd.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_lcd.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_lcd.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_lcd.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_libuv.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_libuv.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_libuv.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_libuv.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_mouse.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_mouse.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_mouse.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_mouse.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_profiler.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_profiler.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_profiler.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_profiler.su ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_touchscreen.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_touchscreen.d ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_touchscreen.o ./Core/Src/lvgl-v9.6.0-lite/src/drivers/nuttx/lv_nuttx_touchscreen.su

.PHONY: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-drivers-2f-nuttx

