################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_display.c \
../Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_display_egl.c \
../Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_fs.c \
../Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_helpers.c \
../Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_indev.c \
../Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_indev_gesture.c \
../Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_screenshot_compare.c 

OBJS += \
./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_display.o \
./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_display_egl.o \
./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_fs.o \
./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_helpers.o \
./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_indev.o \
./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_indev_gesture.o \
./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_screenshot_compare.o 

C_DEPS += \
./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_display.d \
./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_display_egl.d \
./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_fs.d \
./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_helpers.d \
./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_indev.d \
./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_indev_gesture.d \
./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_screenshot_compare.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl-v9.6.0-lite/src/debugging/test/%.o Core/Src/lvgl-v9.6.0-lite/src/debugging/test/%.su Core/Src/lvgl-v9.6.0-lite/src/debugging/test/%.cyclo: ../Core/Src/lvgl-v9.6.0-lite/src/debugging/test/%.c Core/Src/lvgl-v9.6.0-lite/src/debugging/test/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/FFT-implementation-in-C-reduced" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/UI_headers" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/Audio_header" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/Include" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-debugging-2f-test

clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-debugging-2f-test:
	-$(RM) ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_display.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_display.d ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_display.o ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_display.su ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_display_egl.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_display_egl.d ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_display_egl.o ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_display_egl.su ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_fs.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_fs.d ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_fs.o ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_fs.su ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_helpers.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_helpers.d ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_helpers.o ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_helpers.su ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_indev.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_indev.d ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_indev.o ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_indev.su ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_indev_gesture.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_indev_gesture.d ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_indev_gesture.o ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_indev_gesture.su ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_screenshot_compare.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_screenshot_compare.d ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_screenshot_compare.o ./Core/Src/lvgl-v9.6.0-lite/src/debugging/test/lv_test_screenshot_compare.su

.PHONY: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-debugging-2f-test

