/*
 * platform indepent driver interface
 *
 * Coypritht (c) 2017 Goodix
 */
#include <linux/delay.h>
#include <linux/workqueue.h>
#include <linux/of_gpio.h>
#include <linux/gpio.h>
#include <linux/regulator/consumer.h>
#include <linux/timer.h>
#include <linux/err.h>
#include <drm/drm_panel.h>

#include "gf_spi.h"

#if defined(USE_SPI_BUS)
#include <linux/spi/spi.h>
#include <linux/spi/spidev.h>
#elif defined(USE_PLATFORM_BUS)
#include <linux/platform_device.h>
#endif

int check_drm_dt(struct gf_dev *gf_dev)
{
	int count,i = 0;
	struct device *dev = &gf_dev->spi->dev;
	struct device_node *np = dev->of_node;
	struct device_node *node = NULL;
	struct drm_panel *panel = NULL;

	count = of_count_phandle_with_args(np, "panel", NULL);
	if (count <= 0) {
		pr_err("find drm_panel count(%d) fail", count);
		return -ENODEV;
	}

	for (i = 0; i < count; i++) {
		node = of_parse_phandle(np, "panel", i);
		panel = of_drm_find_panel(node);
		of_node_put(node);
		if (!IS_ERR(panel)) {
		pr_err("find drm_panel successfully");
		gf_dev->active_panel = panel;
		return 0;
		}
	}
	pr_err("goodix fp no find drm_panel");

	return -ENODEV;
}

int gf_parse_dts(struct gf_dev *gf_dev)
{
	struct device_node *np = gf_dev->spi->dev.of_node;
	int reset, irq, power, ret;

	reset = of_get_named_gpio(np, "fp-gpio-reset", 0);
	if (reset < 0)
		return reset;
	irq = of_get_named_gpio(np, "fp-gpio-irq", 0);
	if (irq < 0)
		return irq;
	power = of_get_named_gpio(np, "fp-gpio-power", 0);
	if (power < 0)
		return power;

	ret = gpio_request_one(reset, GPIOF_OUT_INIT_LOW, "goodix_reset");
	if (ret)
		return ret;
	ret = gpio_request_one(irq, GPIOF_IN, "goodix_irq");
	if (ret)
		goto free_reset;
	ret = gpio_request_one(power, GPIOF_OUT_INIT_HIGH, "goodix_power");
	if (ret)
		goto free_irq;

	gf_dev->reset_gpio = reset;
	gf_dev->irq_gpio = irq;
	gf_dev->pwr_gpio = power;
	return 0;

free_irq:
	gpio_free(irq);
free_reset:
	gpio_free(reset);
	return ret;
}

void gf_cleanup(struct gf_dev *gf_dev)
{
	if (!gpio_is_valid(gf_dev->reset_gpio))
		return;

	gpio_set_value(gf_dev->pwr_gpio, 0);
	gpio_free(gf_dev->pwr_gpio);
	gpio_free(gf_dev->irq_gpio);
	gpio_free(gf_dev->reset_gpio);
	gf_dev->pwr_gpio = -EINVAL;
	gf_dev->irq_gpio = -EINVAL;
	gf_dev->reset_gpio = -EINVAL;
}

int gf_power_on(struct gf_dev *gf_dev)
{
	int rc = 0;

	if (!gpio_is_valid(gf_dev->pwr_gpio))
		return -ENODEV;
	gpio_direction_output(gf_dev->pwr_gpio, 1);

	/* TODO: add your power control here */
	return rc;
}

int gf_power_off(struct gf_dev *gf_dev)
{
	int rc = 0;

	if (!gpio_is_valid(gf_dev->pwr_gpio))
		return -ENODEV;
	gpio_direction_output(gf_dev->pwr_gpio, 0);

	/* TODO: add your power control here */

	return rc;
}

int gf_hw_reset(struct gf_dev *gf_dev, unsigned int delay_ms)
{
	if (gf_dev == NULL) {
		pr_info("Input buff is NULL.\n");
		return -1;
	}
	//gpio_direction_output(gf_dev->reset_gpio, 1);
	gpio_set_value(gf_dev->reset_gpio, 0);
	usleep_range(11000,11000);
	gpio_set_value(gf_dev->reset_gpio, 1);
	mdelay(delay_ms);
	return 0;
}

int gf_irq_num(struct gf_dev *gf_dev)
{
	if (gf_dev == NULL) {
		pr_info("Input buff is NULL.\n");
		return -1;
	} else {
		return gpio_to_irq(gf_dev->irq_gpio);
	}
}
