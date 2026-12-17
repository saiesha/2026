# VisualLab

VisualLab is an interactive visualization studio for algorithms, mathematics and scientific research. Its core principle: **the representation follows the subject**. A sorting trace, mathematical object, research dataset and molecular structure need different renderers and different validation.

## Current implementation

- Responsive single-page frontend; no client framework or build step.
- Executable bubble, selection and insertion sort traces with measured comparison/write counts.
- Ulam spiral with prime highlighting, Archimedean spiral and a function plot.
- AI planning API at `POST /api/visualize`, using Vercel AI Gateway's OpenAI-compatible Chat Completions endpoint and server-side structured-response validation.
- The API prefers Vercel OIDC (`VERCEL_OIDC_TOKEN`, automatically provided to configured Vercel deployments) and supports an optional `AI_GATEWAY_API_KEY` for local or non-Vercel hosting.
- Research intake uses only the supplied reference and excerpt; the planner must state missing evidence and limitations.
- No model-generated JavaScript or HTML is executed.

## Run locally

Install the Vercel CLI and run `vercel dev` from this folder. For local AI requests, use `vercel link` and `vercel env pull` to obtain a development OIDC token, or configure an untracked `.env.local` with `AI_GATEWAY_API_KEY` and `AI_GATEWAY_MODEL`. Never commit credentials. The deterministic visualizers work without AI configuration.

## Deploy

The Vercel project is configured with Root Directory `Projects/visual-lab`. Set `AI_GATEWAY_MODEL` to an exact model ID currently available in AI Gateway. OIDC is enabled for deployed functions; alternatively add an encrypted `AI_GATEWAY_API_KEY` to Preview and Production. The model currently selected for this project is `openai/gpt-5.4-mini`. Never put credentials in source control.

## Important boundaries

This is a working foundation, not yet an all-domain scientific renderer. The AI creates a typed visualization plan; only sorting and mathematical renderers are implemented. Protein rendering requires actual PDB/mmCIF coordinates and a molecular renderer. Research figure reconstruction requires paper retrieval/OCR and provenance. Unsolved conjectures must remain explicitly unproved unless an accepted proof is supplied and independently checked. See [AI_DESIGN.md](./AI_DESIGN.md) for architecture and roadmap.

## Next engineering milestones

1. N-Queens/backtracking and graph algorithm renderers.
2. Typed visualization-spec schema with per-renderer validators and test fixtures.
3. Trusted data connectors for papers, datasets and PDB/mmCIF.
4. 3D molecular renderer and numerical simulation engines.
5. Retrieval/citation layer, user sessions, quotas and observability.
