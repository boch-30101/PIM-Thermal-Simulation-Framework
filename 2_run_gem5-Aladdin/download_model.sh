model_path=/root/.data/GPT-2

curl https://openaipublic.blob.core.windows.net/gpt-2/models/124M/vocab.bpe > ${model_path}/vocab.bpe
curl https://openaipublic.blob.core.windows.net/gpt-2/models/124M/model.ckpt.data-00000-of-00001  > ${model_path}/gpt2-124M.ckpt
# curl https://openaipublic.blob.core.windows.net/gpt-2/models/355M/model.ckpt.data-00000-of-00001  > ${model_path}/gpt2-355M.ckpt
# curl https://openaipublic.blob.core.windows.net/gpt-2/models/774M/model.ckpt.data-00000-of-00001  > ${model_path}/gpt2-774M.ckpt
# curl https://openaipublic.blob.core.windows.net/gpt-2/models/1558M/model.ckpt.data-00000-of-00001 > ${model_path}/gpt2-1558M.ckpt