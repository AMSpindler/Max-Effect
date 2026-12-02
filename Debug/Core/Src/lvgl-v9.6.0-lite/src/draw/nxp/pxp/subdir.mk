################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_buf_pxp.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp_fill.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp_img.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp_layer.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_pxp_cfg.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_pxp_osa.c \
../Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_pxp_utils.c 

OBJS += \
./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_buf_pxp.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp_fill.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp_img.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp_layer.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_pxp_cfg.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_pxp_osa.o \
./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_pxp_utils.o 

C_DEPS += \
./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_buf_pxp.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp_fill.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp_img.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp_layer.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_pxp_cfg.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_pxp_osa.d \
./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_pxp_utils.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/%.o Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/%.su Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/%.cyclo: ../Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/%.c Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Inc/FFT-implementation-in-C-reduced" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Inc/UI_headers" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Inc/Audio_header" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Drivers/CMSIS_DSP/Include" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw-2f-nxp-2f-pxp

clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw-2f-nxp-2f-pxp:
	-$(RM) ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_buf_pxp.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_buf_pxp.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_buf_pxp.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_buf_pxp.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp_fill.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp_fill.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp_fill.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp_fill.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp_img.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp_img.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp_img.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp_img.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp_layer.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp_layer.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp_layer.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_draw_pxp_layer.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_pxp_cfg.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_pxp_cfg.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_pxp_cfg.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_pxp_cfg.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_pxp_osa.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_pxp_osa.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_pxp_osa.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_pxp_osa.su ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_pxp_utils.cyclo ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_pxp_utils.d ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_pxp_utils.o ./Core/Src/lvgl-v9.6.0-lite/src/draw/nxp/pxp/lv_pxp_utils.su

.PHONY: clean-Core-2f-Src-2f-lvgl-2d-v9-2e-6-2e-0-2d-lite-2f-src-2f-draw-2f-nxp-2f-pxp

