################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/bluestein.c \
../Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/iterative_fft.c \
../Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/mixed_radix.c \
../Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/radix2_dif.c \
../Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/radix2_dit.c \
../Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/radix4.c \
../Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/recursive_fft.c \
../Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/split_radix.c 

OBJS += \
./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/bluestein.o \
./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/iterative_fft.o \
./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/mixed_radix.o \
./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/radix2_dif.o \
./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/radix2_dit.o \
./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/radix4.o \
./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/recursive_fft.o \
./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/split_radix.o 

C_DEPS += \
./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/bluestein.d \
./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/iterative_fft.d \
./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/mixed_radix.d \
./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/radix2_dif.d \
./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/radix2_dit.d \
./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/radix4.d \
./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/recursive_fft.d \
./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/split_radix.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/%.o Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/%.su Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/%.cyclo: ../Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/%.c Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H7A3xx -DARM_MATH_CM7 -c -I../Core/Inc -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Inc/FFT-implementation-in-C-reduced" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Inc/UI_headers" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Inc/Audio_header" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Core/Src/lvgl-v9.6.0-lite" -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Drivers/CMSIS_DSP/Include" -I"/Users/ewan/STM32CubeIDE/workspace_1.19.0/Max_Effect_H7_1.1/Drivers/CMSIS_DSP/PrivateInclude" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Inc-2f-FFT-2d-implementation-2d-in-2d-C-2d-reduced-2f-algorithms-2f-core

clean-Core-2f-Inc-2f-FFT-2d-implementation-2d-in-2d-C-2d-reduced-2f-algorithms-2f-core:
	-$(RM) ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/bluestein.cyclo ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/bluestein.d ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/bluestein.o ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/bluestein.su ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/iterative_fft.cyclo ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/iterative_fft.d ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/iterative_fft.o ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/iterative_fft.su ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/mixed_radix.cyclo ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/mixed_radix.d ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/mixed_radix.o ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/mixed_radix.su ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/radix2_dif.cyclo ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/radix2_dif.d ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/radix2_dif.o ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/radix2_dif.su ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/radix2_dit.cyclo ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/radix2_dit.d ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/radix2_dit.o ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/radix2_dit.su ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/radix4.cyclo ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/radix4.d ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/radix4.o ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/radix4.su ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/recursive_fft.cyclo ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/recursive_fft.d ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/recursive_fft.o ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/recursive_fft.su ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/split_radix.cyclo ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/split_radix.d ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/split_radix.o ./Core/Inc/FFT-implementation-in-C-reduced/algorithms/core/split_radix.su

.PHONY: clean-Core-2f-Inc-2f-FFT-2d-implementation-2d-in-2d-C-2d-reduced-2f-algorithms-2f-core

