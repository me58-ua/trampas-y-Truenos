#ifndef I18N_HPP
#define I18N_HPP

/**
 * @file i18n.hpp
 * @brief Macros y configuración para Internacionalización (I18N)
 * 
 * Este archivo proporciona las macros necesarias para marcar textos
 * traducibles usando GNU gettext.
 * 
 * Uso:
 *   const char* texto = _("Hola Mundo");
 *   const char* plural = ngettext("1 vida", "%d vidas", count);
 */

#ifdef ENABLE_I18N
    #include <libintl.h>
    #include <locale.h>
    
    /**
     * Macro para traducir texto en tiempo de ejecución
     * Uso: _("Texto en español")
     */
    #define _(String) gettext(String)
    
    /**
     * Macro para marcar texto traducible sin traducir inmediatamente
     * Útil para arrays estáticos y constantes inicializadas
     * Uso: static const char* msg = N_("Texto");
     */
    #define N_(String) String
    
    /**
     * Macro para traducir con contexto (desambiguación)
     * Uso: C_("menu", "File") vs C_("tool", "File")
     */
    #define C_(Context, String) pgettext(Context, String)
    
#else
    // Si I18N está deshabilitado, las macros retornan el texto original
    #define _(String) (String)
    #define N_(String) (String)
    #define C_(Context, String) (String)
#endif

#endif // I18N_HPP
