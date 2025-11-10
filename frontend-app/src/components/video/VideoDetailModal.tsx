import DownloadButton from './DownloadButton'

type VideoDetailModalProps = {
  onClose: () => void
}

export default function VideoDetailModal({ onClose }: VideoDetailModalProps) {
  return (
    <div className="fixed inset-0 bg-black/80 flex items-center justify-center" onClick={onClose}>
      <div className="flex flex-col gap-4 bg-white rounded-2xl border border-gray-300 p-4 w-[90%] max-w-md" onClick={(e) => e.stopPropagation()}>
        <h1 className="text-left text-md font-semibold">2025-00-00</h1>
        <div className="aspect-video bg-gray-100 rounded-lg flex items-center justify-center text-gray-500">영상 출력 자리</div>
        <DownloadButton />
      </div>
    </div>
  )
}