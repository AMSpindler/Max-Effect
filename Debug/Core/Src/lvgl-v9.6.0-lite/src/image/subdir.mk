################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/lvgl-v9.6.0-lite/src/image/lv_bin_decoder.c \
../Core/Src/lvgl-v9.6.0-lite/src/image/lv_bmp.c \
../Core/Src/lvgl-v9.6.0-lite/src/image/lv_image_decoder.c \
../Core/Src/lvgl-v9.6.0-lite/src/image/lv_libjpeg_turbo.c \
../Core/Src/lvgl-v9.6.0-lite/src/image/lv_libpng.c \
../Core/Src/lvgl-v9.6.0-lite/src/image/lv_libwebp.c \
../Core/Src/lvgl-v9.6.0-lite/src/image/lv_lodepng.c \
../Core/Src/lvgl-v9.6.0-lite/src/image/lv_tjpgd.c 

OBJS += \
./Core/Src/lvgl-v9.6.0-lite/src/image/lv_bin_decoder.o \
./Core/Src/lvgl-v9.6.0-lite/src/image/lv_bmp.o \
./Core/Src/lvgl-v9.6.0-lite/src/image/lv_image_decoder.o \
./Core/Src/lvgl-v9.6.0-lite/src/image/lv_libjpeg_turbo.o \
./Core/Src/lvgl-v9.6.0-lite/src/image/lv_libpng.o \
./Core/Src/lvgl-v9.6.0-lite/src/image/lv_libwebp.o \
./Core/Src/lvgl-v9.6.0-lite/src/image/lv_lodepng.o \
./Core/Src/lvgl-v9.6.0-lite/src/image/lv_tjpgd.o 

C_DEPS += \
./Core/Src/lvgl-v9.6.0-lite/src/image/lv_bin_decoder.d \
./Core/Src/lvgl-v9.6.0-lite/src/image/lv_bmp.d \
./Core/Src/lvgl-v9.6.0-lite/src/image/lv_image_decoder.d \
./Core/Src/lvgl-v9.6.0-lite/src/image/lv_libjpeg_turbo.d \
./Core/Src/lvgl-v9.6.0-lite/src/image/lv_libpng.d \
./Core/Src/lvgl-v9.6.0-lite/src/image/lv_libwebp.d \
./Core/Src/lvgl-v9.6.0-lite/src/image/lv_lodepng.d \
./Core/Src/lvgl-v9.6.0-lite/src/image/lv_tjpgd.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl-v9.6.0-lite/src/image/%.o Core/Src/lvgl-v9.6.0-lite/src/image/%.su Core/Src/lvgl-v9.6.0-lite/src/image/%.cyclo: ../Core/Src/lvgl-v9.6.0-lite/src/image/%.c Core/Src/lvgl-v9.6.0-lite/src/image/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/FFT-implementation-in-C-reduced" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/UI_headers" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/Audio_header" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/Include" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-image

clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-image:
	-$(RM) ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_bin_decoder.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_bin_decoder.d ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_bin_decoder.o ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_bin_decoder.su ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_bmp.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_bmp.d ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_bmp.o ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_bmp.su ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_image_decoder.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_image_decoder.d ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_image_decoder.o ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_image_decoder.su ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_libjpeg_turbo.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_libjpeg_turbo.d ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_libjpeg_turbo.o ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_libjpeg_turbo.su ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_libpng.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_libpng.d ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_libpng.o ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_libpng.su ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_libwebp.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_libwebp.d ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_libwebp.o ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_libwebp.su ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_lodepng.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_lodepng.d ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_lodepng.o ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_lodepng.su ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_tjpgd.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_tjpgd.d ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_tjpgd.o ./Core/Src/lvgl-v9.6.0-lite/src/image/lv_tjpgd.su

.PHONY: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-image

