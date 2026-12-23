import { readFileSync } from 'node:fs'
import { resolve } from 'node:path'
import { defineConfig, type Plugin } from 'vite'
import vue from '@vitejs/plugin-vue'
import { viteSingleFile } from 'vite-plugin-singlefile'
import { compression } from 'vite-plugin-compression2'

function inlineManifestAndFavicon(): Plugin {
  return {
    name: 'inline-manifest-and-favicon',
    apply: 'build',
    transformIndexHtml: {
      order: 'pre',
      handler(html) {
        const faviconPath = resolve(import.meta.dirname, 'public/favicon.ico')
        const manifestPath = resolve(import.meta.dirname, 'manifest.json')

        const faviconDataUri = `data:image/x-icon;base64,${readFileSync(faviconPath).toString('base64')}`
        const manifest = JSON.parse(readFileSync(manifestPath, 'utf-8')) as {
          icons?: Array<{ src: string; sizes: string; type: string }>
        }

        if (Array.isArray(manifest.icons)) {
          manifest.icons = manifest.icons.map((icon) => ({
            ...icon,
            src: faviconDataUri,
          }))
        }

        const manifestDataUri = `data:application/manifest+json;base64,${Buffer.from(
          JSON.stringify(manifest),
          'utf-8'
        ).toString('base64')}`

        return html
          .replace(/href="\/favicon\.ico"/g, `href="${faviconDataUri}"`)
          .replace(/href="manifest\.json"/g, `href="${manifestDataUri}"`)
      },
    },
  }
}

export default defineConfig({
  build: {
    copyPublicDir: false,
  },
  plugins: [
    inlineManifestAndFavicon(),
    vue(),
    viteSingleFile(),
    compression({
      algorithms: ['gzip'],
      deleteOriginalAssets: true, // Удаляет несжатый index.html, оставляя только .gz
    }),
  ],
})
