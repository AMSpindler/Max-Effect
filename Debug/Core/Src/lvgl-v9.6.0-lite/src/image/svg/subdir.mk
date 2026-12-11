################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg.c \
../Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_decoder.c \
../Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_parser.c \
../Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_render.c \
../Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_token.c 

OBJS += \
./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg.o \
./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_decoder.o \
./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_parser.o \
./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_render.o \
./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_token.o 

C_DEPS += \
./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg.d \
./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_decoder.d \
./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_parser.d \
./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_render.d \
./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_token.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl-v9.6.0-lite/src/image/svg/%.o Core/Src/lvgl-v9.6.0-lite/src/image/svg/%.su Core/Src/lvgl-v9.6.0-lite/src/image/svg/%.cyclo: ../Core/Src/lvgl-v9.6.0-lite/src/image/svg/%.c Core/Src/lvgl-v9.6.0-lite/src/image/svg/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/FFT-implementation-in-C-reduced" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/UI_headers" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Inc/Audio_header" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/Include" -I"C:/Users/Aspin/custom_apps/Max_Effect/Max_Effect_H7_sandbox/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-image-2f-svg

clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-image-2f-svg:
	-$(RM) ./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg.d ./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg.o ./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg.su ./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_decoder.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_decoder.d ./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_decoder.o ./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_decoder.su ./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_parser.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_parser.d ./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_parser.o ./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_parser.su ./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_render.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_render.d ./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_render.o ./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_render.su ./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_token.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_token.d ./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_token.o ./Core/Src/lvgl-v9.6.0-lite/src/image/svg/lv_svg_token.su

.PHONY: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-image-2f-svg

