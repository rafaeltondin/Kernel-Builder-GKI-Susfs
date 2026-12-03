/*
 * vcam_intercept.ko - Intercepta câmera frontal e redireciona para buffer virtual
 * 
 * Este módulo usa kprobes para interceptar chamadas V4L2 e redirecionar
 * a câmera frontal (ID 1) para uma fonte de vídeo externa.
 * 
 * Stealth: opera no nível do kernel, invisível para apps userspace.
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/kprobes.h>
#include <linux/videodev2.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/slab.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Rafael Tondin");
MODULE_DESCRIPTION("Stealth camera intercept for Pixel 11 Pro");
MODULE_VERSION("0.1.0");

/* Configuração */
static int target_camera_id = 1;  /* ID da câmera frontal */
module_param(target_camera_id, int, 0644);
MODULE_PARM_DESC(target_camera_id, "ID da câmera a interceptar (default: 1 = frontal)");

static char *video_source = "/dev/vcam";
module_param(video_source, charp, 0644);
MODULE_PARM_DESC(video_source, "Fonte de vídeo alternativa (default: /dev/vcam)");

/* Estado */
static bool intercept_active = false;

/* Probe no v4l2_open */
static int handler_pre_v4l2_open(struct kprobe *p, struct pt_regs *regs)
{
    /* TODO: Verificar se é a câmera alvo e redirecionar */
    return 0;
}

static struct kprobe kp_v4l2_open = {
    .symbol_name = "v4l2_open",
    .pre_handler = handler_pre_v4l2_open,
};

static int __init vcam_intercept_init(void)
{
    int ret;
    
    pr_info("vcam_intercept: Iniciando módulo (target=%d, source=%s)\n",
            target_camera_id, video_source);
    
    ret = register_kprobe(&kp_v4l2_open);
    if (ret < 0) {
        pr_err("vcam_intercept: Falha ao registrar kprobe: %d\n", ret);
        /* Não é erro fatal - pode ser que o símbolo não exista */
    } else {
        pr_info("vcam_intercept: kprobe registrado em %p\n", kp_v4l2_open.addr);
        intercept_active = true;
    }
    
    pr_info("vcam_intercept: Módulo carregado\n");
    return 0;
}

static void __exit vcam_intercept_exit(void)
{
    if (intercept_active) {
        unregister_kprobe(&kp_v4l2_open);
    }
    pr_info("vcam_intercept: Módulo descarregado\n");
}

module_init(vcam_intercept_init);
module_exit(vcam_intercept_exit);
